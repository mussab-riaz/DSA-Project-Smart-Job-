#include "Stack.h"
#include <iostream>

// Push an action onto the stack instance
void ActionHistoryStack::pushAction(const std::string& type, int id, const std::string& desc, const std::string& payload) {
    ActionRecord record;
    record.actionType = type;
    record.targetId = id;
    record.description = desc;
    record.timestamp = "2026-11-07"; 
    record.payloadJson = payload;

    stack.push_back(record);
    std::cout << "[STACK LOG] Pushed Action: " << type << " (Target ID: " << id << ") | Total Depth: " << stack.size() << "\n";
}

// Pop the most recent action for undo functionality
bool ActionHistoryStack::popAction(ActionRecord& outRecord) {
    if (stack.empty()) {
        std::cout << "[STACK ERROR] Undo failed: Action history stack is empty!\n";
        return false;
    }

    outRecord = stack.back();
    stack.pop_back();
    std::cout << "[STACK LOG] Popped/Undid Action: " << outRecord.actionType << " | Remaining Depth: " << stack.size() << "\n";
    return true;
}


std::vector<ActionRecord> ActionHistoryStack::getAllActions() const {
    std::cout << "[STACK LOG] Retrieved full action history stack. Total records: " << stack.size() << "\n";
    return stack.size() ? stack : std::vector<ActionRecord>();
}


void ActionHistoryStack::clear() {
    stack.clear();
    std::cout << "[STACK LOG] Action history stack cleared.\n";
}