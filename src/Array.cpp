#include <iostream>
#include <string>
using namespace std;

class Job {
public:
    int jobID;
    string title;
    string company;
    string department;
    int vacancies;
};

class JobArray {
private:
    Job jobs[100];
    int count = 0;

public:
    void addJob() {
        if (count >= 100) {
            cout << "Job array is full.\n";
            return;
        }

        cout << "Enter Job ID: ";
        cin >> jobs[count].jobID;

        for (int i = 0; i < count; i++) {
            if (jobs[i].jobID == jobs[count].jobID) {
                cout << "Job ID already exists.\n";
                return;
            }
        }

        cin.ignore(10000, '\n');

        cout << "Enter Job Title: ";
        getline(cin, jobs[count].title);

        cout << "Enter Company Name: ";
        getline(cin, jobs[count].company);

        cout << "Enter Department: ";
        getline(cin, jobs[count].department);

        cout << "Enter Number of Vacancies: ";
        cin >> jobs[count].vacancies;

        count++;
        cout << "Job added successfully.\n";
    }

    void displayJobs() {
        if (count == 0) {
            cout << "No jobs available.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << "\nJob ID: " << jobs[i].jobID;
            cout << "\nTitle: " << jobs[i].title;
            cout << "\nCompany: " << jobs[i].company;
            cout << "\nDepartment: " << jobs[i].department;
            cout << "\nVacancies: " << jobs[i].vacancies;
            cout << "\n----------------------\n";
        }
    }

    void editJob() {
        int id;

        cout << "Enter Job ID to edit: ";
        cin >> id;
        cin.ignore(10000, '\n');

        for (int i = 0; i < count; i++) {
            if (jobs[i].jobID == id) {
                cout << "Enter new Job Title: ";
                getline(cin, jobs[i].title);

                cout << "Enter new Company Name: ";
                getline(cin, jobs[i].company);

                cout << "Enter new Department: ";
                getline(cin, jobs[i].department);

                cout << "Enter new Number of Vacancies: ";
                cin >> jobs[i].vacancies;

                cout << "Job updated successfully.\n";
                return;
            }
        }

        cout << "Job ID not found.\n";
    }
};