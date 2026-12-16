#include <iostream>
#include <vector>
#include <string>

struct Applicant {
    std::string name;
    int id;
};

class BubbleSorter {
public:
    
    void sortByCandidateID(std::vector<Applicant>& applicants) {
        int n = applicants.size();
        bool swapped;

        for (int i = 0; i < n - 1; i++) {
            swapped = false;

            for (int j = 0; j < n - i - 1; j++) {
                
                if (applicants[j].id > applicants[j + 1].id) {
                    std::swap(applicants[j], applicants[j + 1]);
                    swapped = true;
                }
            }

            
            if (!swapped)
                break;
        }
    }
};