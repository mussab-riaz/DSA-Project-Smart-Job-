#include <iostream>
#include <vector>
#include "Candidate.h"
#include "mergesort.h"

void merge(std::vector<Candidate>& arr, int left, int middle, int right) {
    int n1 = middle - left + 1;
    int n2 = right - middle;

    std::vector<Candidate> L(n1);
    std::vector<Candidate> R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[middle + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].score >= R[j].score) { 
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}


void mergeSort(std::vector<Candidate>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);        
        mergeSort(arr, mid + 1, right);   
        merge(arr, left, mid, right);     
    }
}

void mergeSortCandidates(std::vector<Candidate>& candidates) {
    if (!candidates.empty()) {
        mergeSort(candidates, 0, candidates.size() - 1);
    }
}