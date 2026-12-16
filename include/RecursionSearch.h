#ifndef RECURSION_SEARCH_H
#define RECURSION_SEARCH_H

#include <string>
#include <vector>

struct CandidateNode {
    int id;
    std::string name;
    CandidateNode* next;

    CandidateNode(int candidateId, const std::string& candidateName)
        : id(candidateId), name(candidateName), next(nullptr) {}
};

class RecursionSearch {
private:
    static bool searchHelper(CandidateNode* curr, int targetId, int stepCount, std::vector<std::string>& traceLogs);

public:
    
    static bool searchRecursiveWithTrace(CandidateNode* head, int targetId, std::vector<std::string>& traceLogs);
};

#endif