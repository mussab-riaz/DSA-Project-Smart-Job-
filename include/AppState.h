#ifndef APP_STATE_H
#define APP_STATE_H

#include <vector>
#include <string>
#include <mutex>
#include "Candidate.h"
#include "Queue.h"
#include "binarysearch.h"
#include "mergesort.h"
#include "Stack.h"

class AppState {
private:
    std::mutex mtx;
    std::vector<JobItem> jobs;
    ActionHistoryStack historyStack;
    std::string dataDir;

    void sortJobs();
    void seedDefaultData();

public:
    AppState(const std::string& dataDirectory = "backend/data");

    void loadData();
    void saveData();

    // Candidates (Linked List + MergeSort + QuickSort)
    std::vector<Candidate> getAllCandidates();
    bool addCandidate(const Candidate& c, std::string& errorMsg);
    bool deleteCandidate(int id);
    bool findCandidateById(int id, Candidate& out);
    bool findCandidateByEmail(const std::string& email, Candidate& out);
    std::vector<Candidate> getRankedCandidates();
    std::vector<Candidate> getQuickSortedCandidates();
    std::vector<Candidate> getQuickSortedCandidatesWithLogs(std::vector<std::string>& logs);

    // Jobs (Sorted Vector + Binary Search)
    std::vector<JobItem> getAllJobs();
    bool addJob(const JobItem& job, std::string& errorMsg);
    bool deleteJob(int id);
    bool findJobById(int id, JobItem& out);

    // Applications & Interviews (FIFO Queue)
    std::vector<Application> getAllApplications();
    bool submitApplication(const Application& app, std::string& errorMsg);
    bool processNextApplication(Application& outApp);

    // Process the exact shortlisted application selected by the Interview Queue.
    bool processApplicationById(int applicationId, Application& outApp);

    bool updateApplicationStatus(int applicationId, const std::string& newStatus);

    // History (Stack)
    std::vector<ActionRecord> getHistory();
    bool undoLastAction(ActionRecord& outRecord);
};

#endif