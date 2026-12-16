#ifndef LINEAR_SEARCH_H
#define LINEAR_SEARCH_H

#include <vector>
#include "Candidate.h"

int linearSearchCandidate(
    const std::vector<Candidate>& candidates,
    int searchID
);

int linearSearchJob(
    const std::vector<int>& jobIDs,
    int searchID
);

#endif