#include <iostream>
#include <vector>
#include <string>

struct InterviewSchedule {
    std::string candidateName;
    std::string interviewDate; 
};

class InsertionSorter {
public:
   
    void sortByInterviewDate(std::vector<InterviewSchedule>& schedules) {
        int n = schedules.size();
        for (int i = 1; i < n; i++) {
            InterviewSchedule key = schedules[i];
            int j = i - 1;

            
            while (j >= 0 && schedules[j].interviewDate > key.interviewDate) {
                schedules[j + 1] = schedules[j];
                j = j - 1;
            }
            schedules[j + 1] = key;
        }
    }
};