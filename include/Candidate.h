#ifndef CANDIDATE_H
#define CANDIDATE_H

#include <string>
#include <vector>

struct Candidate {
    int id;
    std::string name;
    std::string email;
    std::string skills;
    int experience;
    int score;
    bool shortlisted = false;
};

void addCandidate();
void displayCandidates();
void searchCandidate();
void deleteCandidate();

void getAllCandidates(std::vector<Candidate>& result);

// Programmatic API helpers
bool addCandidateRecord(const Candidate& c);
bool deleteCandidateRecord(int id);
bool findCandidateRecord(int id, Candidate& out);
bool updateCandidateRecord(const Candidate& c);
void clearCandidates();

#endif
