#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <sstream>
#include <fstream>
#include <thread>
#include <mutex>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

struct Request {
    std::string method;
    std::string path;
    std::string rawPath;
    std::map<std::string, std::string> queryParams;
    std::map<std::string, std::string> headers;
    std::string body;
};

struct Response {
    int status = 200;
    std::string contentType = "text/plain";
    std::map<std::string, std::string> headers;
    std::string body;

    void set_json(const std::string& jsonStr) {
        status = 200;
        contentType = "application/json";
        body = jsonStr;
    }

    void set_error(int statusCode, const std::string& errorMsg) {
        status = statusCode;
        contentType = "application/json";
        body = "{\"success\":false,\"error\":\"" + errorMsg + "\"}";
    }

    void set_content(const std::string& content, const std::string& mime) {
        contentType = mime;
        body = content;
    }
};

using RouteHandler = std::function<void(const Request&, Response&)>;

class HttpServer {
private:
    int port;
    std::string staticDir;
    std::map<std::string, RouteHandler> getRoutes;
    std::map<std::string, RouteHandler> postRoutes;
    std::map<std::string, RouteHandler> deleteRoutes;
    SOCKET serverSocket = INVALID_SOCKET;
    bool isRunning = false;

    static std::string urlDecode(const std::string& in) {
        std::string out;
        out.reserve(in.size());
        for (size_t i = 0; i < in.size(); ++i) {
            if (in[i] == '%' && i + 2 < in.size()) {
                int value = 0;
                std::istringstream is(in.substr(i + 1, 2));
                if (is >> std::hex >> value) {
                    out += static_cast<char>(value);
                    i += 2;
                } else {
                    out += in[i];
                }
            } else if (in[i] == '+') {
                out += ' ';
            } else {
                out += in[i];
            }
        }
        return out;
    }

    static std::string getMimeType(const std::string& path) {
        size_t dot = path.find_last_of('.');
        if (dot == std::string::npos) return "text/plain";
        std::string ext = path.substr(dot);
        for (char& c : ext) c = std::tolower(c);
        if (ext == ".html" || ext == ".htm") return "text/html; charset=utf-8";
        if (ext == ".css") return "text/css; charset=utf-8";
        if (ext == ".js") return "application/javascript; charset=utf-8";
        if (ext == ".json") return "application/json";
        if (ext == ".svg") return "image/svg+xml";
        if (ext == ".png") return "image/png";
        if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
        if (ext == ".ico") return "image/x-icon";
        return "text/plain";
    }

    void handleClient(SOCKET clientSocket) {
        char buffer[8192];
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived <= 0) {
            closesocket(clientSocket);
            return;
        }
        buffer[bytesReceived] = '\0';
        std::string raw(buffer, bytesReceived);

        // Find header-body separator
        size_t headerEnd = raw.find("\r\n\r\n");
        if (headerEnd == std::string::npos) {
            headerEnd = raw.find("\n\n");
        }
        std::string headerPart = (headerEnd != std::string::npos) ? raw.substr(0, headerEnd) : raw;
        std::string bodyPart = (headerEnd != std::string::npos) ? raw.substr(headerEnd + (raw[headerEnd] == '\r' ? 4 : 2)) : "";

        std::istringstream stream(headerPart);
        std::string requestLine;
        std::getline(stream, requestLine);
        if (!requestLine.empty() && requestLine.back() == '\r') requestLine.pop_back();

        std::istringstream reqStream(requestLine);
        Request req;
        reqStream >> req.method >> req.rawPath;

        // Parse query params
        size_t qPos = req.rawPath.find('?');
        if (qPos != std::string::npos) {
            req.path = req.rawPath.substr(0, qPos);
            std::string qStr = req.rawPath.substr(qPos + 1);
            std::istringstream qStream(qStr);
            std::string pair;
            while (std::getline(qStream, pair, '&')) {
                size_t eqPos = pair.find('=');
                if (eqPos != std::string::npos) {
                    std::string k = urlDecode(pair.substr(0, eqPos));
                    std::string v = urlDecode(pair.substr(eqPos + 1));
                    req.queryParams[k] = v;
                }
            }
        } else {
            req.path = req.rawPath;
        }

        // Parse headers
        std::string headerLine;
        size_t contentLength = 0;
        while (std::getline(stream, headerLine)) {
            if (!headerLine.empty() && headerLine.back() == '\r') headerLine.pop_back();
            size_t colon = headerLine.find(':');
            if (colon != std::string::npos) {
                std::string name = headerLine.substr(0, colon);
                std::string val = headerLine.substr(colon + 1);
                while (!val.empty() && val[0] == ' ') val.erase(0, 1);
                for (char& c : name) c = std::tolower(c);
                req.headers[name] = val;
                if (name == "content-length") {
                    try { contentLength = std::stoul(val); } catch (...) {}
                }
            }
        }

        // Read remaining body if needed
        req.body = bodyPart;
        while (req.body.size() < contentLength) {
            int more = recv(clientSocket, buffer, sizeof(buffer), 0);
            if (more <= 0) break;
            req.body.append(buffer, more);
        }

        Response res;

        // Handle CORS preflight OPTIONS request
        if (req.method == "OPTIONS") {
            res.status = 204;
            res.body = "";
            sendResponse(clientSocket, res);
            closesocket(clientSocket);
            return;
        }

        // Route matching
        bool handled = false;
        if (req.method == "GET") {
            auto it = getRoutes.find(req.path);
            if (it != getRoutes.end()) {
                it->second(req, res);
                handled = true;
            }
        } else if (req.method == "POST") {
            auto it = postRoutes.find(req.path);
            if (it != postRoutes.end()) {
                it->second(req, res);
                handled = true;
            }
        } else if (req.method == "DELETE") {
            auto it = deleteRoutes.find(req.path);
            if (it != deleteRoutes.end()) {
                it->second(req, res);
                handled = true;
            }
        }

        // If not API route, attempt to serve static file from staticDir
        if (!handled && !staticDir.empty() && req.method == "GET") {
            std::string filePath = req.path;
            if (filePath == "/" || filePath.empty()) {
                filePath = "/index.html";
            }
            std::string fullPath = staticDir + filePath;
            std::ifstream file(fullPath, std::ios::binary);
            if (file.is_open()) {
                std::ostringstream ss;
                ss << file.rdbuf();
                res.status = 200;
                res.set_content(ss.str(), getMimeType(filePath));
                handled = true;
            }
        }

        if (!handled) {
            res.set_error(404, "Endpoint or resource not found: " + req.path);
        }

        sendResponse(clientSocket, res);
        closesocket(clientSocket);
    }

    void sendResponse(SOCKET clientSocket, const Response& res) {
        std::ostringstream out;
        out << "HTTP/1.1 " << res.status << " ";
        switch (res.status) {
            case 200: out << "OK"; break;
            case 201: out << "Created"; break;
            case 204: out << "No Content"; break;
            case 400: out << "Bad Request"; break;
            case 404: out << "Not Found"; break;
            case 409: out << "Conflict"; break;
            case 500: out << "Internal Server Error"; break;
            default: out << "Status " << res.status; break;
        }
        out << "\r\n";
        out << "Content-Type: " << res.contentType << "\r\n";
        out << "Content-Length: " << res.body.size() << "\r\n";
        out << "Access-Control-Allow-Origin: *\r\n";
        out << "Access-Control-Allow-Methods: GET, POST, DELETE, OPTIONS\r\n";
        out << "Access-Control-Allow-Headers: Content-Type, Authorization\r\n";
        out << "Connection: close\r\n";
        for (const auto& [k, v] : res.headers) {
            out << k << ": " << v << "\r\n";
        }
        out << "\r\n";
        out << res.body;

        std::string responseString = out.str();
        send(clientSocket, responseString.c_str(), static_cast<int>(responseString.size()), 0);
    }

public:
    HttpServer(int p) : port(p) {}

    ~HttpServer() {
        stop();
    }

    void setStaticDir(const std::string& dir) {
        staticDir = dir;
    }

    void get(const std::string& path, RouteHandler handler) {
        getRoutes[path] = handler;
    }

    void post(const std::string& path, RouteHandler handler) {
        postRoutes[path] = handler;
    }

    void del(const std::string& path, RouteHandler handler) {
        deleteRoutes[path] = handler;
    }

    bool start() {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed.\n";
            return false;
        }

        serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSocket == INVALID_SOCKET) {
            std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
            WSACleanup();
            return false;
        }

        // Allow address reuse
        int opt = 1;
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(static_cast<u_short>(port));

        if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            std::cerr << "Bind failed on port " << port << ": " << WSAGetLastError() << "\n";
            closesocket(serverSocket);
            WSACleanup();
            return false;
        }

        if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
            std::cerr << "Listen failed: " << WSAGetLastError() << "\n";
            closesocket(serverSocket);
            WSACleanup();
            return false;
        }

        isRunning = true;
        std::cout << "====================================================\n";
        std::cout << "  SmartHire C++ Server Running at http://127.0.0.1:" << port << "\n";
        std::cout << "  Serving Web Frontend from: " << (staticDir.empty() ? "[None]" : staticDir) << "\n";
        std::cout << "====================================================" << std::endl;
        std::cout << "Waiting for incoming HTTP connections..." << std::endl;

        while (isRunning) {
            SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
            if (clientSocket == INVALID_SOCKET) {
                if (!isRunning) break;
                continue;
            }
            std::thread([this, clientSocket]() {
                handleClient(clientSocket);
            }).detach();
        }

        return true;
    }

    void stop() {
        isRunning = false;
        if (serverSocket != INVALID_SOCKET) {
            closesocket(serverSocket);
            serverSocket = INVALID_SOCKET;
        }
        WSACleanup();
    }
};

#endif
