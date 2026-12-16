#include <iostream>
#include <string>
#include <vector>
#include "../include/BinarySearch.h"

using namespace std;

struct Job {
    int id;
    string title;
};

const int MAX_JOBS = 100;

Job jobs[MAX_JOBS] = {
    {101, "Software Engineer Intern"},
    {102, "Cloud Intern"},
    {103, "DevOps Intern"}
};

int jobCount = 3;

void binarySearchJob() {
    int targetId;

    cout << "Enter job ID to search: ";
    cin >> targetId;

    int left = 0;
    int right = jobCount - 1;

    while (left <= right) {
        int middle = left + (right - left) / 2;

        if (jobs[middle].id == targetId) {
            cout << "Job found!\n";
            cout << "Job ID: " << jobs[middle].id << "\n";
            cout << "Job Title: " << jobs[middle].title << "\n";
            return;
        }

        if (jobs[middle].id < targetId) {
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }

    cout << "Job not found.\n";
}

int binarySearchJobItem(const std::vector<JobItem>& jobList, int targetId) {
    int left = 0;
    int right = static_cast<int>(jobList.size()) - 1;

    while (left <= right) {
        int middle = left + (right - left) / 2;

        if (jobList[middle].id == targetId) {
            return middle;
        }

        if (jobList[middle].id < targetId) {
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }

    return -1;
}
