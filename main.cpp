#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;

// ------------------- STUDENT STRUCT -------------------
struct Student {
    int roll;
    string name;
    float cgpa;
};

// ------------------- GLOBAL VARIABLES -------------------
vector<Student> students;
const string filename = "data/students.csv";

// ------------------- FUNCTION DECLARATIONS -------------------
void loadStudents();
void saveStudents();
void addStudent();
void displayStudents();

// ------------------- MAIN FUNCTION -------------------
int main() {
    loadStudents();

    int choice;
    do {
        cout << "\n====== Smart University Management System ======\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if(cin.fail()) {
            cin.clear(); // clear error
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            choice = 0;
        }

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while(choice != 3);

    return 0;
}

// ------------------- LOAD STUDENTS FROM CSV -------------------
void loadStudents() {
    ifstream file(filename);
    if(!file.is_open()) return;

    string line;
    getline(file, line); // skip header
    while(getline(file, line)) {
        stringstream ss(line);
        string rollStr, name, cgpaStr;
        if(!getline(ss, rollStr, ',')) continue;
        if(!getline(ss, name, ',')) continue;
        if(!getline(ss, cgpaStr, ',')) continue;

        Student s;
        s.roll = stoi(rollStr);
        s.name = name;
        s.cgpa = stof(cgpaStr);

        students.push_back(s);
    }

    file.close();
}

// ------------------- SAVE STUDENTS TO CSV -------------------
void saveStudents() {
    ofstream file(filename);
    file << "roll,name,cgpa\n";
    for(auto &s : students) {
        file << s.roll << "," << s.name << "," << s.cgpa << "\n";
    }
    file.close();
}

// ------------------- ADD STUDENT -------------------
void addStudent() {
    Student s;

    // Roll number input
    cout << "Enter Roll Number: ";
    while(!(cin >> s.roll)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number: ";
    }

    // Check for duplicate roll
    for(auto &stu : students) {
        if(stu.roll == s.roll) {
            cout << "Error: Roll number already exists.\n";
            return;
        }
    }

    cin.ignore(); // clear newline left in buffer

    // Name input
    cout << "Enter Name: ";
    getline(cin, s.name);

    // CGPA input
    cout << "Enter CGPA (0.0 - 10.0): ";
    while(!(cin >> s.cgpa) || s.cgpa < 0.0 || s.cgpa > 10.0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid CGPA. Enter 0.0 - 10.0: ";
    }

    students.push_back(s);
    saveStudents();
    cout << "Student added successfully!\n";
}

// ------------------- DISPLAY ALL STUDENTS -------------------
void displayStudents() {
    if(students.empty()) {
        cout << "No students found.\n";
        return;
    }

    cout << "\nRoll\tName\tCGPA\n";
    cout << "-------------------------\n";
    for(auto &s : students) {
        cout << s.roll << "\t" << s.name << "\t" << s.cgpa << "\n";
    }
}
