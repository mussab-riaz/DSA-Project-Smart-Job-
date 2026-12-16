#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include "Candidate.h"

void merge(std::vector<Candidate>& candidates, int left, int middle, int right);
void mergeSort(std::vector<Candidate>& candidates, int left, int right);
void mergeSortCandidates(std::vector<Candidate>& candidates);

#endif