#ifndef SIMPLE_JSON_H
#define SIMPLE_JSON_H

#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <iomanip>

namespace SimpleJson {

enum class Type {
    Null,
    Boolean,
    Number,
    String,
    Array,
    Object
};

class Value {
public:
    Type type = Type::Null;
    bool boolVal = false;
    double numVal = 0.0;
    std::string strVal;
    std::vector<Value> arrVal;
    std::map<std::string, Value> objVal;

    Value() : type(Type::Null) {}
    Value(bool b) : type(Type::Boolean), boolVal(b) {}
    Value(int n) : type(Type::Number), numVal(static_cast<double>(n)) {}
    Value(double n) : type(Type::Number), numVal(n) {}
    Value(const char* s) : type(Type::String), strVal(s ? s : "") {}
    Value(const std::string& s) : type(Type::String), strVal(s) {}

    static Value object() {
        Value v;
        v.type = Type::Object;
        return v;
    }

    static Value array() {
        Value v;
        v.type = Type::Array;
        return v;
    }

    bool isNull() const { return type == Type::Null; }
    bool isBool() const { return type == Type::Boolean; }
    bool isNumber() const { return type == Type::Number; }
    bool isString() const { return type == Type::String; }
    bool isArray() const { return type == Type::Array; }
    bool isObject() const { return type == Type::Object; }

    bool asBool(bool def = false) const {
        return (type == Type::Boolean) ? boolVal : def;
    }

    int asInt(int def = 0) const {
        return (type == Type::Number) ? static_cast<int>(numVal) : def;
    }

    double asDouble(double def = 0.0) const {
        return (type == Type::Number) ? numVal : def;
    }

    std::string asString(const std::string& def = "") const {
        return (type == Type::String) ? strVal : def;
    }

    bool has(const std::string& key) const {
        if (type != Type::Object) return false;
        return objVal.find(key) != objVal.end();
    }

    Value& operator[](const std::string& key) {
        if (type != Type::Object) {
            type = Type::Object;
            objVal.clear();
        }
        return objVal[key];
    }

    const Value& operator[](const std::string& key) const {
        static Value nullVal;
        if (type != Type::Object) return nullVal;
        auto it = objVal.find(key);
        if (it != objVal.end()) return it->second;
        return nullVal;
    }

    Value& operator[](size_t index) {
        if (type != Type::Array) {
            type = Type::Array;
            arrVal.clear();
        }
        if (index >= arrVal.size()) {
            arrVal.resize(index + 1);
        }
        return arrVal[index];
    }

    const Value& operator[](size_t index) const {
        static Value nullVal;
        if (type != Type::Array || index >= arrVal.size()) return nullVal;
        return arrVal[index];
    }

    void push(const Value& v) {
        if (type != Type::Array) {
            type = Type::Array;
            arrVal.clear();
        }
        arrVal.push_back(v);
    }

    size_t size() const {
        if (type == Type::Array) return arrVal.size();
        if (type == Type::Object) return objVal.size();
        return 0;
    }

    static std::string escape(const std::string& s) {
        std::ostringstream o;
        for (char c : s) {
            switch (c) {
                case '"': o << "\\\""; break;
                case '\\': o << "\\\\"; break;
                case '\b': o << "\\b"; break;
                case '\f': o << "\\f"; break;
                case '\n': o << "\\n"; break;
                case '\r': o << "\\r"; break;
                case '\t': o << "\\t"; break;
                default:
                    if (static_cast<unsigned char>(c) <= 0x1f) {
                        o << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(c);
                    } else {
                        o << c;
                    }
            }
        }
        return o.str();
    }

    std::string serialize() const {
        switch (type) {
            case Type::Null:
                return "null";
            case Type::Boolean:
                return boolVal ? "true" : "false";
            case Type::Number: {
                std::ostringstream ss;
                if (numVal == static_cast<long long>(numVal)) {
                    ss << static_cast<long long>(numVal);
                } else {
                    ss << numVal;
                }
                return ss.str();
            }
            case Type::String:
                return "\"" + escape(strVal) + "\"";
            case Type::Array: {
                std::string s = "[";
                for (size_t i = 0; i < arrVal.size(); ++i) {
                    if (i > 0) s += ",";
                    s += arrVal[i].serialize();
                }
                s += "]";
                return s;
            }
            case Type::Object: {
                std::string s = "{";
                size_t i = 0;
                for (auto const& [k, v] : objVal) {
                    if (i > 0) s += ",";
                    s += "\"" + escape(k) + "\":" + v.serialize();
                    i++;
                }
                s += "}";
                return s;
            }
        }
        return "null";
    }

    // Parsing logic
    static Value parse(const std::string& str) {
        size_t index = 0;
        skipWhitespace(str, index);
        Value val = parseValue(str, index);
        return val;
    }

private:
    static void skipWhitespace(const std::string& s, size_t& i) {
        while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) {
            i++;
        }
    }

    static Value parseValue(const std::string& s, size_t& i) {
        skipWhitespace(s, i);
        if (i >= s.size()) return Value();

        char c = s[i];
        if (c == 'n') return parseNull(s, i);
        if (c == 't' || c == 'f') return parseBool(s, i);
        if (c == '"') return parseString(s, i);
        if (c == '[') return parseArray(s, i);
        if (c == '{') return parseObject(s, i);
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) return parseNumber(s, i);

        return Value();
    }

    static Value parseNull(const std::string& s, size_t& i) {
        if (s.substr(i, 4) == "null") {
            i += 4;
            return Value();
        }
        return Value();
    }

    static Value parseBool(const std::string& s, size_t& i) {
        if (s.substr(i, 4) == "true") {
            i += 4;
            return Value(true);
        }
        if (s.substr(i, 5) == "false") {
            i += 5;
            return Value(false);
        }
        return Value(false);
    }

    static Value parseString(const std::string& s, size_t& i) {
        i++; // skip opening quote
        std::string res;
        while (i < s.size()) {
            char c = s[i++];
            if (c == '"') {
                return Value(res);
            }
            if (c == '\\' && i < s.size()) {
                char esc = s[i++];
                switch (esc) {
                    case '"': res += '"'; break;
                    case '\\': res += '\\'; break;
                    case '/': res += '/'; break;
                    case 'b': res += '\b'; break;
                    case 'f': res += '\f'; break;
                    case 'n': res += '\n'; break;
                    case 'r': res += '\r'; break;
                    case 't': res += '\t'; break;
                    default: res += esc; break;
                }
            } else {
                res += c;
            }
        }
        return Value(res);
    }

    static Value parseNumber(const std::string& s, size_t& i) {
        size_t start = i;
        if (s[i] == '-') i++;
        while (i < s.size() && (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.' || s[i] == 'e' || s[i] == 'E' || s[i] == '+' || s[i] == '-')) {
            i++;
        }
        std::string sub = s.substr(start, i - start);
        double d = 0.0;
        try {
            d = std::stod(sub);
        } catch (...) {
            d = 0.0;
        }
        return Value(d);
    }

    static Value parseArray(const std::string& s, size_t& i) {
        Value v = Value::array();
        i++; // skip '['
        skipWhitespace(s, i);
        if (i < s.size() && s[i] == ']') {
            i++;
            return v;
        }
        while (i < s.size()) {
            Value item = parseValue(s, i);
            v.push(item);
            skipWhitespace(s, i);
            if (i < s.size() && s[i] == ',') {
                i++;
                skipWhitespace(s, i);
            } else if (i < s.size() && s[i] == ']') {
                i++;
                break;
            } else {
                break;
            }
        }
        return v;
    }

    static Value parseObject(const std::string& s, size_t& i) {
        Value v = Value::object();
        i++; // skip '{'
        skipWhitespace(s, i);
        if (i < s.size() && s[i] == '}') {
            i++;
            return v;
        }
        while (i < s.size()) {
            skipWhitespace(s, i);
            if (i >= s.size() || s[i] != '"') break;
            Value keyVal = parseString(s, i);
            std::string key = keyVal.asString();
            skipWhitespace(s, i);
            if (i < s.size() && s[i] == ':') {
                i++;
            }
            Value val = parseValue(s, i);
            v[key] = val;
            skipWhitespace(s, i);
            if (i < s.size() && s[i] == ',') {
                i++;
                skipWhitespace(s, i);
            } else if (i < s.size() && s[i] == '}') {
                i++;
                break;
            } else {
                break;
            }
        }
        return v;
    }
};

} // namespace SimpleJson

#endif
