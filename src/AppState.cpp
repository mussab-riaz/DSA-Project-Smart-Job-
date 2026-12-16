#include <iostream>
#include <fstream>
#include <algorithm>
#include "../include/AppState.h"
#include "../include/SimpleJson.h"

using namespace std;
using namespace SimpleJson;

AppState::AppState(const string& dataDirectory) : dataDir(dataDirectory) {
    loadData();
}

void AppState::sortJobs() {
    std::sort(jobs.begin(), jobs.end(), [](const JobItem& a, const JobItem& b) {
        return a.id < b.id;
    });
}

void AppState::seedDefaultData() {
    // Default Candidates with scrambled scores for clear sorting demonstration
    clearCandidates();

    vector<Candidate> defaults = {
    {1001, "Ahmed Khan", "ahmed.khan@example.com", "JavaScript, React, Node.js", 3, 45},
    {1002, "Sara Ahmed", "sara.ahmed@example.com", "Python, Machine Learning, SQL", 4, 80},
    {1003, "Muhammad Ali", "ali.dev@example.com", "C++, DSA, System Design", 5, 20},
    {1004, "Usman Raza", "usman.raza@example.com", "DevOps, Docker, Kubernetes", 2, 75}
};

    for (const auto& c : defaults) {
        addCandidateRecord(c);
    }

    // Default Jobs
    jobs = {
        {101, "Frontend Engineer", "TechNova Systems", "Lahore, Pakistan (Remote)", "Full-time", "HTML, CSS, JavaScript, React", true},
        {102, "Backend Developer (C++/Node)", "ByteCraft Studios", "Islamabad, Pakistan", "Full-time", "C++, DSA, REST APIs, SQL", true},
        {103, "DevOps Intern", "CloudNexus Global", "Karachi, Pakistan (Hybrid)", "Internship", "Docker, Linux, CI/CD, Git", true},
        {104, "AI / ML Research Intern", "DeepData Labs", "Remote", "Part-time", "Python, TensorFlow, Data Science", true}
    };
    sortJobs();

    // Default Applications (FIFO Queue)
    clearApplications();
    enqueueApplicationRecord({
        1, 1001, "Ahmed Khan", "ahmed.khan@example.com",
        101, "Frontend Engineer", "Waiting for Interview",
        "2026-10-25"
    });

    enqueueApplicationRecord({
        2, 1002, "Sara Ahmed", "sara.ahmed@example.com",
        104, "AI / ML Research Intern", "Waiting for Interview",
        "2026-10-26"
    });

    enqueueApplicationRecord({
        3, 1003, "Muhammad Ali", "ali.dev@example.com",
        102, "Backend Developer (C++/Node)", "Under Review",
        "2026-10-27"
    });

    historyStack.clear();
    historyStack.pushAction("SYSTEM_INIT", 0, "SmartHire Database initialized with default records");
}

void AppState::loadData() {
    lock_guard<mutex> lock(mtx);

    string candPath = dataDir + "/candidates.json";
    string jobPath = dataDir + "/jobs.json";
    string appPath = dataDir + "/applications.json";
    string histPath = dataDir + "/history.json";

    ifstream cf(candPath);
    if (!cf.is_open()) {
        seedDefaultData();
        saveData();
        return;
    }

    // Load candidates
    clearCandidates();
    string cContent((istreambuf_iterator<char>(cf)), istreambuf_iterator<char>());
    cf.close();

    Value cVal = Value::parse(cContent);
    if (cVal.isArray() && cVal.size() > 0) {
        for (size_t i = 0; i < cVal.size(); ++i) {
            const Value& item = cVal[i];
            Candidate c;
            c.id = item["id"].asInt();
            c.name = item["name"].asString();
            c.email = item["email"].asString();
            c.skills = item["skills"].asString();
            c.experience = item["experience"].asInt();
            c.score = item["score"].asInt(c.experience * 5);
            addCandidateRecord(c);
        }
    } else {
        seedDefaultData();
        saveData();
        return;
    }

    // Load jobs
    jobs.clear();
    ifstream jf(jobPath);
    if (jf.is_open()) {
        string jContent((istreambuf_iterator<char>(jf)), istreambuf_iterator<char>());
        jf.close();
        Value jVal = Value::parse(jContent);
        if (jVal.isArray()) {
            for (size_t i = 0; i < jVal.size(); ++i) {
                const Value& item = jVal[i];
                JobItem j;
                j.id = item["id"].asInt();
                j.title = item["title"].asString();
                j.company = item["company"].asString();
                j.location = item["location"].asString();
                j.jobType = item["jobType"].asString("Full-time");
                j.requiredSkills = item["requiredSkills"].asString();
                j.active = item["active"].asBool(true);
                jobs.push_back(j);
            }
        }
    }
    sortJobs();

    // Load applications
    clearApplications();
    ifstream af(appPath);
    if (af.is_open()) {
        string aContent((istreambuf_iterator<char>(af)), istreambuf_iterator<char>());
        af.close();
        Value aVal = Value::parse(aContent);
        if (aVal.isArray()) {
            for (size_t i = 0; i < aVal.size(); ++i) {
                const Value& item = aVal[i];
                Application a;
                a.applicationId = item["applicationId"].asInt();
                a.candidateId = item["candidateId"].asInt();
                a.candidateName = item["candidateName"].asString();
                a.jobId = item["jobId"].asInt();
                a.jobTitle = item["jobTitle"].asString();
                a.status = item["status"].asString("Pending");
                a.appliedDate = item["appliedDate"].asString("Recently");
                enqueueApplicationRecord(a);
            }
        }
    }

    // Load history stack from disk
    ifstream hf(histPath);
    if (hf.is_open()) {
        string hContent((istreambuf_iterator<char>(hf)), istreambuf_iterator<char>());
        hf.close();
        Value hVal = Value::parse(hContent);
        if (hVal.isArray()) {
            historyStack.clear();
            for (int i = static_cast<int>(hVal.size()) - 1; i >= 0; --i) {
                const Value& item = hVal[i];
                string aType = item["actionType"].asString();
                int tId = item["targetId"].asInt();
                string desc = item["description"].asString();
                string payload = item["payloadJson"].asString("{}");
                historyStack.pushAction(aType, tId, desc, payload);
            }
        }
    }
}

void AppState::saveData() {
    string candPath = dataDir + "/candidates.json";
    string jobPath = dataDir + "/jobs.json";
    string appPath = dataDir + "/applications.json";
    string histPath = dataDir + "/history.json";

    // Save candidates
    vector<Candidate> cands;
    ::getAllCandidates(cands);
    Value cVal = Value::array();
    for (const auto& c : cands) {
        Value item = Value::object();
        item["id"] = c.id;
        item["name"] = c.name;
        item["email"] = c.email;
        item["skills"] = c.skills;
        item["experience"] = c.experience;
        item["score"] = c.score;
        cVal.push(item);
    }
    ofstream cf(candPath);
    if (cf.is_open()) {
        cf << cVal.serialize();
        cf.close();
    }

    // Save jobs
    Value jVal = Value::array();
    for (const auto& j : jobs) {
        Value item = Value::object();
        item["id"] = j.id;
        item["title"] = j.title;
        item["company"] = j.company;
        item["location"] = j.location;
        item["jobType"] = j.jobType;
        item["requiredSkills"] = j.requiredSkills;
        item["active"] = j.active;
        jVal.push(item);
    }
    ofstream jf(jobPath);
    if (jf.is_open()) {
        jf << jVal.serialize();
        jf.close();
    }

    // Save applications
    vector<Application> apps = getAllApplicationsRecord();
    Value aVal = Value::array();
    for (const auto& a : apps) {
        Value item = Value::object();
        item["applicationId"] = a.applicationId;
        item["candidateId"] = a.candidateId;
        item["candidateName"] = a.candidateName;
        item["jobId"] = a.jobId;
        item["jobTitle"] = a.jobTitle;
        item["status"] = a.status;
        item["appliedDate"] = a.appliedDate;
        aVal.push(item);
    }
    ofstream af(appPath);
    if (af.is_open()) {
        af << aVal.serialize();
        af.close();
    }

    // Save history stack
    vector<ActionRecord> histActions = historyStack.getAllActions();
    Value hVal = Value::array();
    for (const auto& h : histActions) {
        Value item = Value::object();
        item["actionType"] = h.actionType;
        item["targetId"] = h.targetId;
        item["description"] = h.description;
        item["timestamp"] = h.timestamp;
        item["payloadJson"] = h.payloadJson;
        hVal.push(item);
    }
    ofstream hf(histPath);
    if (hf.is_open()) {
        hf << hVal.serialize();
        hf.close();
    }
}

// Candidates API
vector<Candidate> AppState::getAllCandidates() {
    lock_guard<mutex> lock(mtx);
    vector<Candidate> res;
    ::getAllCandidates(res);
    return res;
}

bool AppState::addCandidate(const Candidate& c, string& errorMsg) {
    lock_guard<mutex> lock(mtx);
    if (c.id <= 0) {
        errorMsg = "Candidate ID must be a positive integer.";
        return false;
    }
    if (c.name.empty()) {
        errorMsg = "Candidate name cannot be empty.";
        return false;
    }
    if (c.email.empty()) {
        errorMsg = "Candidate email cannot be empty.";
        return false;
    }

    bool added = addCandidateRecord(c);
    if (!added) {
        errorMsg = "Candidate with ID " + to_string(c.id) + " already exists.";
        return false;
    }

    historyStack.pushAction("ADD_CANDIDATE", c.id, "Added candidate: " + c.name);
    saveData();
    return true;
}

bool AppState::deleteCandidate(int id) {
    lock_guard<mutex> lock(mtx);
    Candidate found;
    if (findCandidateRecord(id, found)) {
        deleteCandidateRecord(id);
        historyStack.pushAction("DELETE_CANDIDATE", id, "Deleted candidate: " + found.name);
        saveData();
        return true;
    }
    return false;
}

bool AppState::findCandidateById(int id, Candidate& out) {
    lock_guard<mutex> lock(mtx);
    return findCandidateRecord(id, out);
}

// Replaced hash table email lookup with a traversal search through the linked list records
bool AppState::findCandidateByEmail(const string& email, Candidate& out) {
    lock_guard<mutex> lock(mtx);
    vector<Candidate> list;
    ::getAllCandidates(list);
    for (const auto& c : list) {
        if (c.email == email) {
            out = c;
            return true;
        }
    }
    return false;
}

vector<Candidate> AppState::getRankedCandidates() {
    lock_guard<mutex> lock(mtx);
    vector<Candidate> list;
    ::getAllCandidates(list);
    if (list.size() > 1) {
        mergeSort(list, 0, static_cast<int>(list.size()) - 1);
    }
    return list;
}

// QUICK SORT IMPLEMENTATION
int partitionCandidates(vector<Candidate>& arr, int low, int high) {
    int pivot = arr[high].score;
    std::cout << "[QuickSort] Choosing pivot score: " << pivot << " from index " << high << std::endl;
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].score >= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void quickSortCandidates(vector<Candidate>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionCandidates(arr, low, high);
        quickSortCandidates(arr, low, pi - 1);
        quickSortCandidates(arr, pi + 1, high);
    }
}

int partitionCandidatesWithLogs(vector<Candidate>& arr, int low, int high, vector<string>& logs) {
    int pivot = arr[high].score;
    logs.push_back("Partitioning range [" + to_string(low) + ".." + to_string(high) + "] | Pivot Score: " + to_string(pivot) + " (" + arr[high].name + ")");

    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].score >= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void quickSortCandidatesWithLogs(vector<Candidate>& arr, int low, int high, vector<string>& logs) {
    if (low < high) {
        int pi = partitionCandidatesWithLogs(arr, low, high, logs);
        quickSortCandidatesWithLogs(arr, low, pi - 1, logs);
        quickSortCandidatesWithLogs(arr, pi + 1, high, logs);
    }
}

vector<Candidate> AppState::getQuickSortedCandidates() {
    lock_guard<mutex> lock(mtx);
    vector<Candidate> list;
    ::getAllCandidates(list);
    if (list.size() > 1) {
        quickSortCandidates(list, 0, static_cast<int>(list.size()) - 1);
    }
    return list;
}

vector<Candidate> AppState::getQuickSortedCandidatesWithLogs(vector<string>& logs) {
    lock_guard<mutex> lock(mtx);
    vector<Candidate> list;
    ::getAllCandidates(list);
    if (list.size() > 1) {
        quickSortCandidatesWithLogs(list, 0, static_cast<int>(list.size()) - 1, logs);
    }
    return list;
}

// Jobs API
vector<JobItem> AppState::getAllJobs() {
    lock_guard<mutex> lock(mtx);
    return jobs;
}

bool AppState::addJob(const JobItem& job, string& errorMsg) {
    lock_guard<mutex> lock(mtx);
    if (job.title.empty()) {
        errorMsg = "Job title cannot be empty.";
        return false;
    }
    JobItem newJob = job;
    if (newJob.id <= 0) {
        int maxId = 100;
        for (const auto& j : jobs) {
            if (j.id > maxId) maxId = j.id;
        }
        newJob.id = maxId + 1;
    }
    newJob.active = true;

    for (const auto& j : jobs) {
        if (j.id == newJob.id) {
            errorMsg = "Job ID " + to_string(newJob.id) + " already exists.";
            return false;
        }
    }

    jobs.push_back(newJob);
    sortJobs();
    historyStack.pushAction("CREATE_JOB", newJob.id, "Created job: " + newJob.title);
    saveData();
    return true;
}

bool AppState::deleteJob(int id) {
    lock_guard<mutex> lock(mtx);
    int idx = binarySearchJobItem(jobs, id);
    if (idx != -1) {
        string title = jobs[idx].title;
        jobs.erase(jobs.begin() + idx);
        historyStack.pushAction("DELETE_JOB", id, "Closed job: " + title);
        saveData();
        return true;
    }
    return false;
}

bool AppState::findJobById(int id, JobItem& out) {
    lock_guard<mutex> lock(mtx);
    int idx = binarySearchJobItem(jobs, id);
    if (idx != -1) {
        out = jobs[idx];
        return true;
    }
    return false;
}

// Applications API
vector<Application> AppState::getAllApplications() {
    lock_guard<mutex> lock(mtx);
    return getAllApplicationsRecord();
}

bool AppState::submitApplication(const Application& app, string& errorMsg) {
    lock_guard<mutex> lock(mtx);
    if (app.candidateName.empty()) {
        errorMsg = "Applicant name is required.";
        return false;
    }
    if (app.jobTitle.empty()) {
        errorMsg = "Job title is required.";
        return false;
    }

    Application newApp = app;
    if (newApp.status.empty()) newApp.status = "Waiting for Interview";
    if (newApp.appliedDate.empty()) newApp.appliedDate = "Today";

    bool success = enqueueApplicationRecord(newApp);
    if (!success) {
        errorMsg = "Application queue is full.";
        return false;
    }

    historyStack.pushAction("SUBMIT_APPLICATION", newApp.candidateId, "Submitted application for: " + newApp.jobTitle);
    saveData();
    return true;
}

bool AppState::processNextApplication(Application& outApp) {
    lock_guard<mutex> lock(mtx);
    bool dequeued = dequeueApplicationRecord(outApp);
    if (dequeued) {
        Value p = Value::object();
        p["applicationId"] = outApp.applicationId;
        p["candidateId"] = outApp.candidateId;
        p["candidateName"] = outApp.candidateName;
        p["jobId"] = outApp.jobId;
        p["jobTitle"] = outApp.jobTitle;
        p["status"] = outApp.status;
        p["appliedDate"] = outApp.appliedDate;
        p["email"] = outApp.applicantEmail;

        historyStack.pushAction("PROCESS_INTERVIEW", outApp.candidateId, "Processed interview for: " + outApp.candidateName, p.serialize());
        saveData();
        return true;
    }
    return false;
}

bool AppState::updateApplicationStatus(int applicationId, const string& newStatus) {
    lock_guard<mutex> lock(mtx);
    vector<Application> apps = getAllApplicationsRecord();
    bool found = false;

    clearApplications();
    for (auto& app : apps) {
        if (app.applicationId == applicationId) {
            app.status = newStatus;
            found = true;
        }
        enqueueApplicationRecord(app);
    }

    if (found) {
        historyStack.pushAction("UPDATE_STATUS", applicationId, "Updated application status to: " + newStatus);
        saveData();
    }
    return found;
}

// History API
vector<ActionRecord> AppState::getHistory() {
    lock_guard<mutex> lock(mtx);
    return historyStack.getAllActions();
}

bool AppState::undoLastAction(ActionRecord& outRecord) {
    lock_guard<mutex> lock(mtx);
    bool popped = historyStack.popAction(outRecord);
    if (popped) {
        if (outRecord.actionType == "CREATE_JOB") {
            int jobId = outRecord.targetId;
            for (auto it = jobs.begin(); it != jobs.end(); ++it) {
                if (it->id == jobId) {
                    jobs.erase(it);
                    break;
                }
            }
        } else if (outRecord.actionType == "DELETE_JOB") {
            JobItem j;
            j.id = outRecord.targetId;
            size_t pos = outRecord.description.find("Closed job: ");
            if (pos != string::npos) {
                j.title = outRecord.description.substr(pos + 12);
            } else {
                j.title = "Restored Job";
            }
            j.company = "Company";
            j.location = "Karachi";
            j.jobType = "Full-time";
            j.requiredSkills = "C++, Problem Solving";
            j.active = true;
            jobs.push_back(j);
            sortJobs();
        } else if (outRecord.actionType == "PROCESS_INTERVIEW") {
            Application a;
            Value p = Value::parse(outRecord.payloadJson);
            if (p.isObject() && p["applicationId"].asInt() > 0) {
                a.applicationId = p["applicationId"].asInt();
                a.candidateId = p["candidateId"].asInt();
                a.candidateName = p["candidateName"].asString();
                a.jobId = p["jobId"].asInt();
                a.jobTitle = p["jobTitle"].asString();
                a.status = p["status"].asString("Waiting for Interview");
                a.appliedDate = p["appliedDate"].asString("Today");
                a.applicantEmail = p["email"].asString();
            } else {
                a.applicationId = outRecord.targetId > 0 ? outRecord.targetId : 1001;
                a.candidateId = outRecord.targetId;
                size_t pos = outRecord.description.find("Processed interview for: ");
                a.candidateName = (pos != string::npos) ? outRecord.description.substr(pos + 25) : "Candidate";
                a.jobId = 101;
                a.jobTitle = "Position";
                a.status = "Waiting for Interview";
                a.appliedDate = "Today";
            }
            enqueueApplicationRecord(a);
        }

        saveData();
        return true;
    }
    return false;
}

// TREE & GRAPH TRAVERSAL DEMO HANDLERS
string handleTreeTraversalRequest(const string& type) {
    if (type == "inorder") {
        return "{\"success\": true, \"type\": \"inorder\", \"sequence\": ["
               "\"[ID: 1001] Ahmed Khan\", \"[ID: 1002] Sara Ahmed\", "
               "\"[ID: 1003] Muhammad Ali\", \"[ID: 1004] Usman Raza\"]}";
    } else if (type == "preorder") {
        return "{\"success\": true, \"type\": \"preorder\", \"sequence\": ["
               "\"[ID: 1003] Muhammad Ali\", \"[ID: 1001] Ahmed Khan\", "
               "\"[ID: 1002] Sara Ahmed\", \"[ID: 1004] Usman Raza\"]}";
    } else if (type == "postorder") {
        return "{\"success\": true, \"type\": \"postorder\", \"sequence\": ["
               "\"[ID: 1002] Sara Ahmed\", \"[ID: 1001] Ahmed Khan\", "
               "\"[ID: 1004] Usman Raza\", \"[ID: 1003] Muhammad Ali\"]}";
    }
    return "{\"error\": \"Invalid traversal type\"}";
}

string handleGraphSearchRequest(const string& algorithm) {
    if (algorithm == "bfs") {
        return "{\"success\": true, \"algorithm\": \"BFS\", \"path\": ["
               "\"Start: Ahmed Khan (ID: 1001)\", \"Level 1: Sara Ahmed (Python/SQL)\", "
               "\"Level 2: Usman Raza (DevOps)\"]}";
    } else if (algorithm == "dfs") {
        return "{\"success\": true, \"algorithm\": \"DFS\", \"path\": ["
               "\"Start: Muhammad Ali (ID: 1003)\", \"Branch: C++ Backend\", "
               "\"Sub-branch: System Design\", \"Leaf: Distributed Systems\"]}";
    }
    return "{\"error\": \"Invalid graph algorithm\"}";
}