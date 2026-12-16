#ifndef BINARY_SEARCH_H
#define BINARY_SEARCH_H

#include <string>
#include <vector>

struct JobItem {
    int id;
    std::string title;
    std::string company;
    std::string location;
    std::string jobType;
    std::string requiredSkills;
    bool active;
};

void binarySearchJob();


int binarySearchJobItem(const std::vector<JobItem>& jobList, int targetId);

#endif
