#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <string>

struct Node {
    int id;
    std::string name;
    Node* next;

    Node(int _id, std::string _name) {
        id = _id;
        name = _name;
        next = nullptr;
    }
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList();
    ~LinkedList();

    void insertAtTail(int id, std::string name); 
    void display();                              
};

#endif