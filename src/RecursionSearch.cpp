#include "../include/RecursionSearch.h"

bool RecursionSearch::searchHelper(CandidateNode* curr, int targetId, int stepCount, std::vector<std::string>& traceLogs) {
    
    if (curr == nullptr) {
        traceLogs.push_back("Step " + std::to_string(stepCount) + ": Reached end of list (nullptr). Base case reached: Target ID #" + std::to_string(targetId) + " not found.");
        return false;
    }

    traceLogs.push_back("Step " + std::to_string(stepCount * 2 - 1) + ": [Call Frame " + std::to_string(stepCount) + "] Checking Candidate ID #" + std::to_string(curr->id) + " (" + curr->name + ")");

    
    if (curr->id == targetId) {
        traceLogs.push_back("Step " + std::to_string(stepCount * 2) + ": Match found! ID #" + std::to_string(curr->id) + " == #" + std::to_string(targetId) + ". Base case hit -> Unwinding call stack.");
        return true;
    }

  
    traceLogs.push_back("Step " + std::to_string(stepCount * 2) + ": ID #" + std::to_string(curr->id) + " != #" + std::to_string(targetId) + ". Recursing to curr->next...");
    return searchHelper(curr->next, targetId, stepCount + 1, traceLogs);
}

bool RecursionSearch::searchRecursiveWithTrace(CandidateNode* head, int targetId, std::vector<std::string>& traceLogs) {
    traceLogs.clear();
    traceLogs.push_back("Initiating recursive search for Candidate ID #" + std::to_string(targetId) + "...");

    bool found = searchHelper(head, targetId, 1, traceLogs);

    if (found) {
        traceLogs.push_back("Result: Candidate ID #" + std::to_string(targetId) + " located via recursive traversal.");
    } else {
        traceLogs.push_back("Result: Candidate ID #" + std::to_string(targetId) + " not found.");
    }

    return found;
}