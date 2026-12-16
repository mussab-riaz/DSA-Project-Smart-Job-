#ifndef QUEUE_H
#define QUEUE_H

#include <string>
#include <vector>

struct Application {
    int applicationId;
    int candidateId;
    std::string candidateName;
    std::string applicantEmail;
    int jobId;
    std::string jobTitle;
    std::string status;
    std::string appliedDate;
    std::string notes;
};
void submitApplication();
void processNextApplication();
void displayApplications();


bool enqueueApplicationRecord(const Application& app);
bool dequeueApplicationRecord(Application& outApp);
std::vector<Application> getAllApplicationsRecord();
bool updateApplicationRecord(int applicationId, const std::string& newStatus, const std::string& notes);
void clearApplications();

#endif
