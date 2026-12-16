#include <iostream>
#include <vector>

class SalarySorter {
private:
    
    int partition(std::vector<double>& salaries, int low, int high) {
        double pivot = salaries[high]; 
        int i = (low - 1);             

        for (int j = low; j <= high - 1; j++) {
            
            if (salaries[j] >= pivot) {
                i++;
                std::swap(salaries[i], salaries[j]);
            }
        }
        std::swap(salaries[i + 1], salaries[high]);
        return (i + 1);
    }

    
    void quickSort(std::vector<double>& salaries, int low, int high) {
        if (low < high) {
            int pi = partition(salaries, low, high);

            // Recursively sort elements before and after partition
            quickSort(salaries, low, pi - 1);
            quickSort(salaries, pi + 1, high);
        }
    }

public:
    
    void sortSalaries(std::vector<double>& salaries) {
        if (!salaries.empty()) {
            quickSort(salaries, 0, salaries.size() - 1);
        }
    }
};