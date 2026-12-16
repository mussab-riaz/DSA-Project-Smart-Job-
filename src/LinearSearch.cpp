#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
struct JobListing {
    int jobId;
    std::string title;
    std::string company;
    std::string location;
    std::vector<std::string> skills;
};
class JobSearchEngine {
private:
    std::string toLower(std::string str) {
        std::transform(str.begin(), str.end(), str.begin(), ::tolower);
        return str;
    }
public:
    std::vector<JobListing> searchJobs(const std::vector<JobListing>& jobs, const std::string& query) {
        std::vector<JobListing> results;
        std::string lowerQuery = toLower(query);
        for (const auto& job : jobs) {
            bool matched = false;

            if (toLower(job.title).find(lowerQuery) != std::string::npos) {
                matched = true;
            }
            
            else if (toLower(job.company).find(lowerQuery) != std::string::npos) {
                matched = true;
            }
           
            else {
                for (const auto& skill : job.skills) {
                    if (toLower(skill).find(lowerQuery) != std::string::npos) {
                        matched = true;
                        break;
                    }
                }
            }   
            if (matched) {
                results.push_back(job);
            }
        }
        return results;
    }
};