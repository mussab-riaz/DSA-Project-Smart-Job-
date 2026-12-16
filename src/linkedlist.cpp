#include "../include/LinkedList.h"
#include <iostream>

LinkedList::LinkedList() {
    head = nullptr;
}

LinkedList::~LinkedList() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

void LinkedList::insertAtTail(int id, std::string name) {
    Node* newNode = new Node(id, name);
    if (head == nullptr) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void LinkedList::display() {
    Node* current = head;
    std::cout << "Singly Linked List: ";
    while (current != nullptr) {
        std::cout << "[" << current->id << ": " << current->name << "] -> ";
        current = current->next;
    }
    std::cout << "nullptr" << std::endl;
}