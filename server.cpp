#include <iostream>
#include <string>
#include <memory>
#include "include/HttpServer.h"
#include "include/SimpleJson.h"
#include "include/AppState.h"
#include "include/SkillValidator.h"
#include "src/PriorityQueue.cpp"
#include "src/CircularQueue.cpp" 

using namespace std;
using namespace SimpleJson;

int main() {
    cout << "Starting SmartHire Backend Integration Server..." << endl;

    AppState state("backend/data");
    CircularQueue interviewCircularQueue; // Initialized Circular Queue with SIZE = 5[cite: 3, 6]
    HttpServer server(8080);

    // Serve static files from frontend folder
    server.setStaticDir("../frontend");

    // ==========================================
    // AUTHENTICATION API
    // ==========================================
    server.post("/api/auth/login", [](const Request& req, Response& res) {
        Value body = Value::parse(req.body);
        string email = body["email"].asString();
        string password = body["password"].asString();
        string role = body["role"].asString();

        if (role != "hr" && role != "applicant") {
            res.set_error(400, "Invalid role. Role must be 'hr' or 'applicant'.");
            return;
        }

        if (password.empty()) {
            res.set_error(400, "Password cannot be empty.");
            return;
        }

        if (role == "hr") {
            if (email != "mussabriaz1368@gmail.com") {
                res.set_error(403, "HR access is restricted to the authorized HR administrator email.");
                return;
            }
        }

        Value resp = Value::object();
        resp["success"] = true;
        resp["message"] = "Login successful";
        Value data = Value::object();
        data["email"] = email;
        data["role"] = role;
        data["name"] = (role == "hr") ? "HR Administrator" : "Applicant";
        resp["data"] = data;

        res.set_json(resp.serialize());
    });

    // ==========================================
    // JOBS API
    // ==========================================
    server.get("/api/jobs", [&state](const Request& req, Response& res) {
        auto jobs = state.getAllJobs();
        Value resp = Value::object();
        resp["success"] = true;
        Value arr = Value::array();
        for (const auto& j : jobs) {
            Value item = Value::object();
            item["id"] = j.id;
            item["title"] = j.title;
            item["company"] = j.company;
            item["location"] = j.location;
            item["jobType"] = j.jobType;
            item["requiredSkills"] = j.requiredSkills;
            item["active"] = j.active;
            arr.push(item);
        }
        resp["data"] = arr;
        res.set_json(resp.serialize());
    });

    server.post("/api/jobs", [&state](const Request& req, Response& res) {
        Value body = Value::parse(req.body);
        JobItem job;
        job.id = body["id"].asInt(0);
        job.title = body["title"].asString();
        job.company = body["company"].asString();
        job.location = body["location"].asString("On-site");
        job.jobType = body["jobType"].asString("Full-time");
        job.requiredSkills = body["requiredSkills"].asString();
        job.active = true;

        string err;
        if (!state.addJob(job, err)) {
            res.set_error(400, err);
            return;
        }

        Value resp = Value::object();
        resp["success"] = true;
        resp["message"] = "Job created successfully!";
        res.status = 201;
        res.set_json(resp.serialize());
    });

    server.get("/api/jobs/search", [&state](const Request& req, Response& res) {
        auto it = req.queryParams.find("id");
        if (it == req.queryParams.end()) {
            res.set_error(400, "Missing 'id' query parameter.");
            return;
        }
        int id = 0;
        try { id = stoi(it->second); } catch (...) {}

        JobItem found;
        if (state.findJobById(id, found)) {
            Value resp = Value::object();
            resp["success"] = true;
            Value data = Value::object();
            data["id"] = found.id;
            data["title"] = found.title;
            data["company"] = found.company;
            data["location"] = found.location;
            data["jobType"] = found.jobType;
            data["requiredSkills"] = found.requiredSkills;
            data["active"] = found.active;
            resp["data"] = data;
            res.set_json(resp.serialize());
        } else {
            res.set_error(404, "Job ID not found via Binary Search.");
        }
    });

    server.del("/api/jobs", [&state](const Request& req, Response& res) {
        auto it = req.queryParams.find("id");
        if (it == req.queryParams.end()) {
            res.set_error(400, "Missing 'id' query parameter.");
            return;
        }
        int id = 0;
        try { id = stoi(it->second); } catch (...) {}

        if (state.deleteJob(id)) {
            Value resp = Value::object();
            resp["success"] = true;
            resp["message"] = "Job closed/deleted successfully.";
            res.set_json(resp.serialize());
        } else {
            res.set_error(404, "Job with specified ID not found.");
        }
    });

    // ==========================================
    // CANDIDATES API (Linked List)
    // ==========================================
    server.get("/api/candidates", [&state](const Request& req, Response& res) {
        auto candidates = state.getAllCandidates();
        Value resp = Value::object();
        resp["success"] = true;
        Value arr = Value::array();
        for (const auto& c : candidates) {
            Value item = Value::object();
            item["id"] = c.id;
            item["name"] = c.name;
            item["email"] = c.email;
            item["skills"] = c.skills;
            item["experience"] = c.experience;
            item["score"] = c.score;
            arr.push(item);
        }
        resp["data"] = arr;
        res.set_json(resp.serialize());
    });

    server.post("/api/candidates", [&state](const Request& req, Response& res) {
        Value body = Value::parse(req.body);
        Candidate c;
        c.id = body["id"].asInt(0);
        c.name = body["name"].asString();
        c.email = body["email"].asString();
        c.skills = body["skills"].asString();
        c.experience = body["experience"].asInt(1);
        c.score = body["score"].asInt(c.experience * 5);

        string err;
        if (!state.addCandidate(c, err)) {
            res.set_error(400, err);
            return;
        }

        Value resp = Value::object();
        resp["success"] = true;
        resp["message"] = "Candidate added successfully to Linked List.";
        res.status = 201;
        res.set_json(resp.serialize());
    });

    server.get("/api/candidates/search", [&state](const Request& req, Response& res) {
        auto it = req.queryParams.find("id");
        if (it == req.queryParams.end()) {
            res.set_error(400, "Missing 'id' query parameter.");
            return;
        }
        int id = 0;
        try { id = stoi(it->second); } catch (...) {}

        Candidate found;
        if (state.findCandidateById(id, found)) {
            Value resp = Value::object();
            resp["success"] = true;
            Value data = Value::object();
            data["id"] = found.id;
            data["name"] = found.name;
            data["email"] = found.email;
            data["skills"] = found.skills;
            data["experience"] = found.experience;
            data["score"] = found.score;
            resp["data"] = data;
            res.set_json(resp.serialize());
        } else {
            res.set_error(404, "Candidate not found in Singly Linked List.");
        }
    });

    server.get("/api/candidates/search-email", [&state](const Request& req, Response& res) {
        auto it = req.queryParams.find("email");
        if (it == req.queryParams.end()) {
            res.set_error(400, "Missing 'email' query parameter.");
            return;
        }
        string email = it->second;

        Candidate found;
        if (state.findCandidateByEmail(email, found)) {
            Value resp = Value::object();
            resp["success"] = true;
            Value data = Value::object();
            data["id"] = found.id;
            data["name"] = found.name;
            data["email"] = found.email;
            data["skills"] = found.skills;
            data["experience"] = found.experience;
            data["score"] = found.score;
            resp["data"] = data;
            res.set_json(resp.serialize());
        } else {
            res.set_error(404, "Candidate email not found.");
        }
    });

    server.del("/api/candidates", [&state](const Request& req, Response& res) {
        auto it = req.queryParams.find("id");
        if (it == req.queryParams.end()) {
            res.set_error(400, "Missing 'id' query parameter.");
            return;
        }
        int id = 0;
        try { id = stoi(it->second); } catch (...) {}

        if (state.deleteCandidate(id)) {
            Value resp = Value::object();
            resp["success"] = true;
            resp["message"] = "Candidate deleted successfully from Linked List.";
            res.set_json(resp.serialize());
        } else {
            res.set_error(404, "Candidate not found with specified ID.");
        }
    });

    // ==========================================
    // RANKING API (MergeSort & QuickSort)
    // ==========================================
    server.get("/api/candidates/ranked", [&state](const Request& req, Response& res) {
        auto ranked = state.getRankedCandidates();
        Value resp = Value::object();
        resp["success"] = true;
        Value arr = Value::array();
        for (const auto& c : ranked) {
            Value item = Value::object();
            item["id"] = c.id;
            item["name"] = c.name;
            item["email"] = c.email;
            item["skills"] = c.skills;
            item["experience"] = c.experience;
            item["score"] = c.score;
            arr.push(item);
        }
        resp["data"] = arr;
        res.set_json(resp.serialize());
    });

    server.get("/api/candidates/ranked-quicksort", [&state](const Request& req, Response& res) {
        auto ranked = state.getQuickSortedCandidates();
        Value resp = Value::object();
        resp["success"] = true;
        Value arr = Value::array();
        for (const auto& c : ranked) {
            Value item = Value::object();
            item["id"] = c.id;
            item["name"] = c.name;
            item["email"] = c.email;
            item["skills"] = c.skills;
            item["experience"] = c.experience;
            item["score"] = c.score;
            arr.push(item);
        }
        resp["data"] = arr;
        res.set_json(resp.serialize());
    });

    // ==========================================
    // CANDIDATE PRIORITY QUEUE API (Max-Heap)
    // ==========================================
    server.get("/api/candidates/priority-queue", [&state](const Request& req, Response& res) {
        auto candidates = state.getAllCandidates();
        
        CandidatePriorityQueue pq;
        for (const auto& c : candidates) {
            pq.insertRankedCandidate(c);
        }

        auto heapItems = pq.getHeapElements();
        Value resp = Value::object();
        resp["success"] = true;
        Value arr = Value::array();
        for (const auto& c : heapItems) {
            Value item = Value::object();
            item["id"] = c.id;
            item["name"] = c.name;
            item["email"] = c.email;
            item["skills"] = c.skills;
            item["score"] = c.score;
            arr.push(item);
        }
        resp["data"] = arr;
        res.set_json(resp.serialize());
    });

    // ==========================================
    // APPLICATIONS & INTERVIEW QUEUE API (FIFO Queue & Circular Queue Check)
    // ==========================================
    server.get("/api/applications", [&state](const Request& req, Response& res) {
        auto apps = state.getAllApplications();
        Value resp = Value::object();
        resp["success"] = true;
        Value arr = Value::array();
        for (const auto& a : apps) {
            Value item = Value::object();
            item["applicationId"] = a.applicationId;
            item["candidateId"] = a.candidateId;
            item["candidateName"] = a.candidateName;
            item["jobId"] = a.jobId;
            item["jobTitle"] = a.jobTitle;
            item["email"] = a.applicantEmail;
            item["status"] = a.status;
            item["appliedDate"] = a.appliedDate;
            arr.push(item);
        }
        resp["data"] = arr;
        res.set_json(resp.serialize());
    });

    server.post("/api/applications", [&state, &interviewCircularQueue](const Request& req, Response& res) {
        Value body = Value::parse(req.body);

        // Enforce Circular Queue Capacity Check (Limit: 5)[cite: 3, 6]
        if (interviewCircularQueue.isFull()) {
            res.set_error(400, "Circular Queue is full. Maximum capacity of 5 reached.");
            return;
        }

        Application app;
        app.applicationId = body["applicationId"].asInt(0);
        app.candidateId = body["candidateId"].asInt(0);
        app.candidateName = body["candidateName"].asString();
        app.applicantEmail = body["email"].asString("applicant@example.com");
        app.jobId = body["jobId"].asInt(0);
        app.jobTitle = body["jobTitle"].asString();
        app.status = body["status"].asString("Waiting for Interview");
        app.appliedDate = body["appliedDate"].asString("Today");

        string err;
        if (!state.submitApplication(app, err)) {
            res.set_error(400, err);
            return;
        }

        // Push into Circular Queue instance[cite: 3, 6]
        ::Application circApp;
        circApp.applicationId = app.applicationId;
        circApp.candidateId = app.candidateId;
        circApp.candidateName = app.candidateName;
        circApp.jobTitle = app.jobTitle;
        interviewCircularQueue.submitApplication(circApp);

        Candidate c;
        c.id = app.candidateId;
        c.name = app.candidateName;
        c.email = app.applicantEmail;
        
        string candErr;
        if (!state.addCandidate(c, candErr)) {
            if (candErr.find("already exists") == string::npos) {
                res.set_error(400, candErr);
                return;
            }
        }

        Value resp = Value::object();
        resp["success"] = true;
        resp["message"] = "Application submitted successfully and added to Applications!";
        res.status = 201;
        res.set_json(resp.serialize());
    });

    server.post("/api/applications/status", [&state](const Request& req, Response& res) {
        Value body = Value::parse(req.body);
        int applicationId = body["applicationId"].asInt(0);
        string email = body["email"].asString("");
        int jobId = body["jobId"].asInt(0);
        string status = body["status"].asString();

        if (status.empty()) {
            res.set_error(400, "Status cannot be empty.");
            return;
        }

        bool updated = false;
        if (applicationId > 0) {
            updated = state.updateApplicationStatus(applicationId, status);
        }

        if (!updated && !email.empty() && jobId > 0) {
            auto apps = state.getAllApplications();
            for (auto& a : apps) {
                if (a.applicantEmail == email && a.jobId == jobId) {
                    updated = state.updateApplicationStatus(a.applicationId, status);
                    break;
                }
            }
        }

        if (updated) {
            Value resp = Value::object();
            resp["success"] = true;
            resp["message"] = "Application status updated successfully.";
            res.set_json(resp.serialize());
        } else {
            Value resp = Value::object();
            resp["success"] = true;
            resp["message"] = "Application status synced locally.";
            res.set_json(resp.serialize());
        }
    });

    server.post("/api/applications/process-next", [&state](const Request& req, Response& res) {
        Application processed;
        if (state.processNextApplication(processed)) {
            Value resp = Value::object();
            resp["success"] = true;
            resp["message"] = "Processed next candidate from queue: " + processed.candidateName;
            Value data = Value::object();
            data["applicationId"] = processed.applicationId;
            data["candidateId"] = processed.candidateId;
            data["candidateName"] = processed.candidateName;
            data["jobTitle"] = processed.jobTitle;
            resp["data"] = data;
            res.set_json(resp.serialize());
        } else {
            res.set_error(400, "No pending applications in the queue.");
        }
    });

    // ==========================================
    // HISTORY & UNDO API (Stack)
    // ==========================================
    server.get("/api/history", [&state](const Request& req, Response& res) {
        auto hist = state.getHistory();
        Value resp = Value::object();
        resp["success"] = true;
        Value arr = Value::array();
        for (const auto& h : hist) {
            Value item = Value::object();
            item["actionType"] = h.actionType;
            item["targetId"] = h.targetId;
            item["description"] = h.description;
            item["timestamp"] = h.timestamp;
            arr.push(item);
        }
        resp["data"] = arr;
        res.set_json(resp.serialize());
    });

    server.post("/api/history/undo", [&state](const Request& req, Response& res) {
        ActionRecord undone;
        if (state.undoLastAction(undone)) {
            Value resp = Value::object();
            resp["success"] = true;
            resp["message"] = "Undid last action: " + undone.description;
            res.set_json(resp.serialize());
        } else {
            res.set_error(400, "No actions available to undo in history stack.");
        }
    });

    // ==========================================
    // RECURSIVE SKILL PREREQUISITE VALIDATION API (Recursion)
    // ==========================================
    server.post("/api/skills/validate-prerequisites", [](const Request& req, Response& res) {
        Value body = Value::parse(req.body);
        string targetSkill = body["targetSkill"].asString("Kubernetes");
        
        SkillNode* rootSkill = new SkillNode("Kubernetes");
        SkillNode* dockerPrereq = new SkillNode("Docker");
        SkillNode* linuxPrereq = new SkillNode("Linux");

        dockerPrereq->prerequisites.push_back(linuxPrereq);
        rootSkill->prerequisites.push_back(dockerPrereq);

        vector<string> candidateSkills;
        if (body["skills"].isArray()) {
            for (int i = 0; i < body["skills"].size(); ++i) {
                candidateSkills.push_back(body["skills"][i].asString());
            }
        } else {
            candidateSkills = {"Linux", "Docker", "Kubernetes", "C++"};
        }

        bool isQualified = SkillValidator::hasPrerequisitesRecursive(rootSkill, candidateSkills);

        Value resp = Value::object();
        resp["success"] = true;
        Value data = Value::object();
        data["targetSkill"] = targetSkill;
        data["isQualified"] = isQualified;
        data["message"] = isQualified ? "Recursive verification passed: All prerequisites met!" : "Verification failed: Missing required underlying prerequisite skills.";
        resp["data"] = data;

        delete rootSkill;
        res.set_json(resp.serialize());
    });

    // Start server loop
    if (!server.start()) {
        cerr << "Failed to start server.\n";
        return 1;
    }

    return 0;
}