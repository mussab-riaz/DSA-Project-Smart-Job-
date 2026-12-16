#include <iostream>
#include "../include/Candidate.h"

using namespace std;

struct Node {
    Candidate data;
    Node* next;
};

Node* head = nullptr;

void addCandidate() {
    Candidate c;

    cout << "Enter candidate ID: ";
    cin >> c.id;

    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == c.id) {
            cout << "Candidate ID already exists.\n";
            return;
        }
        current = current->next;
    }

    cin.ignore(10000, '\n');

    cout << "Enter name: ";
    getline(cin, c.name);

    cout << "Enter email: ";
    getline(cin, c.email);

    cout << "Enter skills: ";
    getline(cin, c.skills);

    cout << "Enter years of experience: ";
    cin >> c.experience;

    c.score = c.experience * 5;
    c.shortlisted = false;

    Node* newNode = new Node;
    newNode->data = c;
    newNode->next = head;
    head = newNode;

    cout << "Candidate added successfully!\n";
}

void displayCandidates() {
    Node* current = head;

    if (current == nullptr) {
        cout << "No candidates available.\n";
        return;
    }

    while (current != nullptr) {
        cout << "\nID: " << current->data.id;
        cout << "\nName: " << current->data.name;
        cout << "\nEmail: " << current->data.email;
        cout << "\nSkills: " << current->data.skills;
        cout << "\nExperience: "
             << current->data.experience << " years";
        cout << "\nScore: " << current->data.score;
        cout << "\nShortlisted: " << (current->data.shortlisted ? "Yes" : "No") << "\n";

        current = current->next;
    }
}

void searchCandidate() {
    int id;

    cout << "Enter candidate ID to search: ";
    cin >> id;

    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == id) {
            cout << "Candidate found: "
                 << current->data.name << "\n";
            cout << "Email: " << current->data.email << "\n";
            return;
        }

        current = current->next;
    }

    cout << "Candidate not found.\n";
}

void deleteCandidate() {
    int id;

    cout << "Enter candidate ID to delete: ";
    cin >> id;

    Node* current = head;
    Node* previous = nullptr;

    while (current != nullptr &&
           current->data.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Candidate not found.\n";
        return;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;

    cout << "Candidate deleted successfully.\n";
}

void getAllCandidates(std::vector<Candidate>& result)
{
    result.clear();

    Node* current = head;

    while (current != nullptr)
    {
        result.push_back(current->data);
        current = current->next;
    }
}

bool addCandidateRecord(const Candidate& c) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == c.id) {
            return false;
        }
        current = current->next;
    }

    Node* newNode = new Node;
    newNode->data = c;
    if (newNode->data.score <= 0) {
        newNode->data.score = newNode->data.experience * 5;
    }
    newNode->next = head;
    head = newNode;
    return true;
}

bool deleteCandidateRecord(int id) {
    Node* current = head;
    Node* previous = nullptr;

    while (current != nullptr && current->data.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
    return true;
}

bool findCandidateRecord(int id, Candidate& out) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            out = current->data;
            return true;
        }
        current = current->next;
    }
    return false;
}

bool updateCandidateRecord(const Candidate& c) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == c.id) {
            current->data = c;
            if (current->data.score <= 0) {
                current->data.score = current->data.experience * 5;
            }
            return true;
        }
        current = current->next;
    }
    return false;
}

void clearCandidates() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}
