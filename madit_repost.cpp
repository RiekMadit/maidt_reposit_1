
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

// Structure to store student information
struct Student {
    int rollNo;
    string name;
    float marks;
};

// Store all student records
vector<Student> students;

// Calculate grade
string calculateGrade(float marks) {
    if (marks >= 90)
        return "A+";
    else if (marks >= 80)
        return "A";
    else if (marks >= 70)
        return "B";
    else if (marks >= 60)
        return "C";
    else if (marks >= 40)
        return "D";
    else
        return "F";
}

// Save records to a file
void saveStudents() {
    ofstream file("students.txt");

    for (const Student &s : students) {
        file << s.rollNo << "|"
             << s.name << "|"
             << s.marks << "\n";
    }

    file.close();
}

// Load records from a file
void loadStudents() {
    ifstream file("students.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Student s;
        string roll, marks;

        if (getline(ss, roll, '|') &&
            getline(ss, s.name, '|') &&
            getline(ss, marks, '|')) {

            try {
                s.rollNo = stoi(roll);
                s.marks = stof(marks);

                if (s.rollNo > 0 && s.marks >= 0 &&
                    s.marks <= 100) {
                    students.push_back(s);
                }
            }
            catch (...) {
                // Skip invalid records
            }
        }
    }

    file.close();
}

// Check whether a roll number already exists
bool rollNumberExists(int rollNo) {
    for (const Student &s : students) {
        if (s.rollNo == rollNo)
            return true;
    }
    return false;
}

// Add a new student
void addStudent() {
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    if (s.rollNo <= 0 || rollNumberExists(s.rollNo)) {
        cout << "Invalid or duplicate roll number!\n";
        return;
    }

    cout << "Enter Student Name: ";
    getline(cin >> ws, s.name);

    cout << "Enter Marks (0-100): ";
    cin >> s.marks;

    if (s.marks < 0 || s.marks > 100) {
        cout << "Invalid marks!\n";
        return;
    }

    students.push_back(s);
    saveStudents();

    cout << "Student added successfully!\n";
}

// Display all students
void displayStudents() {
    if (students.empty()) {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n========== STUDENT RECORDS ==========\n";

    cout << left << setw(12) << "Roll No"
         << setw(25) << "Name"
         << setw(12) << "Marks"
         << "Grade\n";

    cout << "------------------------------------------------\n";

    for (const Student &s : students) {
        cout << left << setw(12) << s.rollNo
             << setw(25) << s.name
             << setw(12) << s.marks
             << calculateGrade(s.marks) << "\n";
    }
}

// Search for a student
void searchStudent() {
    int rollNo;

    cout << "\nEnter Roll Number to Search: ";
    cin >> rollNo;

    for (const Student &s : students) {
        if (s.rollNo == rollNo) {
            cout << "\nStudent Found!\n";
            cout << "Roll Number: " << s.rollNo << "\n";
            cout << "Name: " << s.name << "\n";
            cout << "Marks: " << s.marks << "\n";
            cout << "Grade: " << calculateGrade(s.marks) << "\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// Update student information
void updateStudent() {
    int rollNo;

    cout << "\nEnter Roll Number to Update: ";
    cin >> rollNo;

    for (Student &s : students) {
        if (s.rollNo == rollNo) {
            cout << "Enter New Name: ";
            getline(cin >> ws, s.name);

            cout << "Enter New Marks (0-100): ";
            cin >> s.marks;

            if (s.marks < 0 || s.marks > 100) {
                cout << "Invalid marks! Update cancelled.\n";
                return;
            }

            saveStudents();
            cout << "Student updated successfully!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// Delete a student
void deleteStudent() {
    int rollNo;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> rollNo;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].rollNo == rollNo) {
            students.erase(students.begin() + i);
            saveStudents();

            cout << "Student deleted successfully!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// Main function
int main() {
    int choice;

    loadStudents();

    do {
        cout << "\n====================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "====================================\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                saveStudents();
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
