#include <iostream>
#include <string>
#include "../include/Queue.h"
using namespace std;



class CircularQueue {
private:
    static const int SIZE = 10;
    Application queue[SIZE];
    int front;
    int rear;
    int count;

public:
    CircularQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == SIZE;
    }

    void submitApplication(Application app) {
        if (isFull()) {
            cout << "Queue is full. Application cannot be added right now.\n";
            return;
        }

        rear = (rear + 1) % SIZE;
        queue[rear] = app;
        count++;

        cout << "Application " << app.applicationId
             << " added to the waiting queue.\n";
    }

    
    void processNextApplication() {
        if (isEmpty()) {
            cout << "There are no pending applications.\n";
            return;
        }

        Application app = queue[front];

        cout << "Processing application " << app.applicationId
             << " for " << app.candidateName
             << " (" << app.jobTitle << ").\n";

        front = (front + 1) % SIZE;
        count--;
    }

    void displayQueue() {
        if (isEmpty()) {
            cout << "The waiting queue is empty.\n";
            return;
        }

        cout << "\nPending applications (oldest first):\n";

        for (int i = 0; i < count; i++) {
            int index = (front + i) % SIZE;

            cout << "Application ID: " << queue[index].applicationId
                 << ", Candidate: " << queue[index].candidateName
                 << ", Job: " << queue[index].jobTitle << '\n';
        }
    }
};