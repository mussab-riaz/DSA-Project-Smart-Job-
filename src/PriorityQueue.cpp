#include <iostream>
#include <vector>
#include "../include/Candidate.h"

using namespace std;


class CandidatePriorityQueue {
private:
    static const int SIZE = 100;
    Candidate heap[SIZE];
    int count;

    void swapCandidates(Candidate &a, Candidate &b) {
        Candidate temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[parent].score >= heap[index].score)
                break;

            swapCandidates(heap[parent], heap[index]);
            index = parent;
        }
    }

public:
    CandidatePriorityQueue() {
        count = 0;
    }

    bool isEmpty() const {
        return count == 0;
    }

    
    void insertRankedCandidate(const Candidate &candidate) {
        if (count >= SIZE) {
            cout << "Priority queue is full.\n";
            return;
        }

        heap[count] = candidate;
        heapifyUp(count);
        count++;
    }

    
    void displayPriorityOrder() const {
        if (isEmpty()) {
            cout << "No candidates in priority queue.\n";
            return;
        }

        cout << "✓ Max-Heap Priority Order: ";
        for (int i = 0; i < count; i++) {
            cout << heap[i].name << " (" << heap[i].score << "pts)";
            if (i < count - 1) {
                cout << " → ";
            }
        }
        cout << endl;
    }

    
    vector<Candidate> getHeapElements() const {
        vector<Candidate> list;
        for (int i = 0; i < count; i++) {
            list.push_back(heap[i]);
        }
        return list;
    }
};