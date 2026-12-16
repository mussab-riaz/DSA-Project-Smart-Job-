#ifndef SKILL_VALIDATOR_H
#define SKILL_VALIDATOR_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Node structure for candidate linked list (Supports Recursive ID Search)
struct CandidateNode {
    int id;
    std::string name;
    CandidateNode* next;

    CandidateNode(int candidateId, std::string candidateName) 
        : id(candidateId), name(candidateName), next(nullptr) {}
};

// Represents a skill node with nested prerequisites (Tree Recursion)
struct SkillNode {
    std::string skillName;
    std::vector<SkillNode*> prerequisites; // Nested prerequisite sub-skills

    // Constructor
    SkillNode(std::string name) : skillName(name) {}

    
    ~SkillNode() {
        for (auto prereq : prerequisites) {
            delete prereq;
        }
    }
};

class SkillValidator {
public:
    // RECURSIVE FUNCTION 1: Candidate ID Lookup via Singly Linked List Traversal
    static bool searchCandidateRecursive(CandidateNode* curr, int targetId) {
        // Base Case 1: End of list reached
        if (curr == nullptr) return false;

      
        if (curr->id == targetId) return true;

      
        return searchCandidateRecursive(curr->next, targetId);
    }


    static bool hasPrerequisitesRecursive(SkillNode* currentSkill, const std::vector<std::string>& candidateSkills) {
        
        if (currentSkill == nullptr) return true;

        
        bool hasCurrent = false;
        for (const std::string& candSkill : candidateSkills) {
            std::string tempCand = candSkill;
            std::string tempReq = currentSkill->skillName;
            std::transform(tempCand.begin(), tempCand.end(), tempCand.begin(), ::tolower);
            std::transform(tempReq.begin(), tempReq.end(), tempReq.begin(), ::tolower);

            if (tempCand.find(tempReq) != std::string::npos || tempReq.find(tempCand) != std::string::npos) {
                hasCurrent = true;
                break;
            }
        }

        
        if (!hasCurrent) {
            return false;
        }

        for (SkillNode* prereq : currentSkill->prerequisites) {
            if (!hasPrerequisitesRecursive(prereq, candidateSkills)) {
                return false; 
            }
        }

        return true; 
    }
};

#endif 