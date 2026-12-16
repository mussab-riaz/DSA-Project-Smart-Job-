#ifndef INSERTION_SORT_H
#define INSERTION_SORT_H

#include <vector>
#include "Candidate.h"

void insertionSortCandidates(std::vector<Candidate>& candidates);

void displayInsertionSortedCandidates(
    const std::vector<Candidate>& candidates
);

#endif