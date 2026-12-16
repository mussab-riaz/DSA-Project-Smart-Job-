#include <iostream>
#include <limits>
#include <vector>
#include "../include/Queue.h"

using namespace std;

const int MAX_APPLICATIONS = 100;

Application applicationQueue[MAX_APPLICATIONS];

int frontIndex = 0;
int rearIndex = -1;
int nextApplicationId = 1;

void submitApplication() {
    if (rearIndex == MAX_APPLICATIONS - 1) {
        cout << "Queue is full.\n";
        return;
    }

    Application app;

    app.applicationId = nextApplicationId++;

    cout << "Enter candidate ID: ";
    cin >> app.candidateId;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter job title: ";
    getline(cin, app.jobTitle);

    app.status = "Pending";
    app.appliedDate = "Today";

    applicationQueue[++rearIndex] = app;

    cout << "Application submitted successfully!\n";
    cout << "Application ID: " << app.applicationId << "\n";
}

void processNextApplication() {
    if (frontIndex > rearIndex) {
        cout << "No pending applications.\n";
        return;
    }

    Application app = applicationQueue[frontIndex++];

    cout << "Processing application "
         << app.applicationId << "\n";
    cout << "Candidate ID: " << app.candidateId << "\n";
    cout << "Job: " << app.jobTitle << "\n";
}

void displayApplications() {
    if (frontIndex > rearIndex) {
        cout << "No pending applications.\n";
        return;
    }

    cout << "\n--- Pending Applications ---\n";

    for (int i = frontIndex; i <= rearIndex; i++) {
        cout << "Application ID: "
             << applicationQueue[i].applicationId << "\n";
        cout << "Candidate ID: "
             << applicationQueue[i].candidateId << "\n";
        cout << "Job: "
             << applicationQueue[i].jobTitle << "\n\n";
    }
}

bool enqueueApplicationRecord(const Application& app) {
    if (rearIndex >= MAX_APPLICATIONS - 1) {
        return false;
    }
    Application newApp = app;
    if (newApp.applicationId <= 0) {
        newApp.applicationId = nextApplicationId++;
    } else if (newApp.applicationId >= nextApplicationId) {
        nextApplicationId = newApp.applicationId + 1;
    }
    applicationQueue[++rearIndex] = newApp;
    return true;
}

bool dequeueApplicationRecord(Application& outApp) {
    if (frontIndex > rearIndex) {
        return false;
    }
    outApp = applicationQueue[frontIndex++];
    return true;
}

std::vector<Application> getAllApplicationsRecord() {
    std::vector<Application> list;
    for (int i = frontIndex; i <= rearIndex; i++) {
        list.push_back(applicationQueue[i]);
    }
    return list;
}

bool updateApplicationRecord(int applicationId, const std::string& newStatus, const std::string& notes) {
    for (int i = frontIndex; i <= rearIndex; i++) {
        if (applicationQueue[i].applicationId == applicationId) {
            applicationQueue[i].status = newStatus;
            if (!notes.empty()) {
                applicationQueue[i].notes = notes;
            }
            return true;
        }
    }
    return false;
}

void clearApplications() {
    frontIndex = 0;
    rearIndex = -1;
    nextApplicationId = 1;
}
