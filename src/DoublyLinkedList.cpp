#include <iostream>
#include <string>

struct ActivityNode {
    std::string activityName;
    int id;
    ActivityNode* prev;
    ActivityNode* next;

    ActivityNode(std::string name, int activityId) 
        : activityName(name), id(activityId), prev(nullptr), next(nullptr) {}
};

class RecruitmentActivityTracker {
private:
    ActivityNode* head;
    ActivityNode* tail;
    ActivityNode* currentPtr;

public:
    RecruitmentActivityTracker() : head(nullptr), tail(nullptr), currentPtr(nullptr) {}

    
    void addActivity(std::string name, int id) {
        ActivityNode* newNode = new ActivityNode(name, id);
        if (!head) {
            head = tail = currentPtr = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    
    bool moveNext() {
        if (currentPtr && currentPtr->next) {
            currentPtr = currentPtr->next;
            return true;
        }
        return false;
    }

    bool movePrevious() {
        if (currentPtr && currentPtr->prev) {
            currentPtr = currentPtr->prev;
            return true;
        }
        return false;
    }

    ActivityNode* getCurrent() const {
        return currentPtr;
    }
};