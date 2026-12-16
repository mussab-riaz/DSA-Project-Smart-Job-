#ifndef STACK_H
#define STACK_H

#include <string>
#include <vector>

struct ActionRecord {
    std::string actionType;
    int targetId;
    std::string description;
    std::string timestamp;
    std::string payloadJson;
};

class ActionHistoryStack {
private:
    std::vector<ActionRecord> stack;
public:
    void pushAction(const std::string& type, int id, const std::string& desc, const std::string& payload = "{}");
    bool popAction(ActionRecord& outRecord);
    std::vector<ActionRecord> getAllActions() const;
    void clear();
};

#endif
