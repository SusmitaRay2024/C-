#include <iostream>
#include <vector>
#include <string>
#include <iomanip>   // for std::setprecision and std::setw
#include <limits>    // <--- ADD THIS to use std::numeric_limits

// A simple struct to hold student data
struct Student {
    std::string name;
    int marks1;
    int marks2;
    int marks3;
};

// Function declarations
void showMenu();
void addStudent(std::vector<Student>& students);
void showAll(const std::vector<Student>& students);
double averageMarks(const Student& s);
char letterGrade(double avg);

int main() {
    std::vector<Student> students;
    int choice;

    do {
        showMenu();
        std::cout << "Enter choice: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear newline

        switch (choice) {
            case 1:
                addStudent(students);
                break;
            case 2:
                showAll(students);
                break;
            case 3:
                std::cout << "Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
        std::cout << "\n";
    } while (choice != 3);

    return 0;
}

void showMenu() {
    std::cout << "===== Student Grade Calculator =====\n";
    std::cout << "1. Add a student\n";
    std::cout << "2. Show all students\n";
    std::cout << "3. Exit\n";
}

void addStudent(std::vector<Student>& students) {
    Student s;
    std::cout << "Enter student's name: ";
    std::getline(std::cin, s.name);

    std::cout << "Enter marks for subject 1 (0-100): ";
    while (!(std::cin >> s.marks1) || s.marks1 < 0 || s.marks1 > 100) {
        std::cout << "Invalid input. Enter 0-100: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Enter marks for subject 2 (0-100): ";
    while (!(std::cin >> s.marks2) || s.marks2 < 0 || s.marks2 > 100) {
        std::cout << "Invalid input. Enter 0-100: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Enter marks for subject 3 (0-100): ";
    while (!(std::cin >> s.marks3) || s.marks3 < 0 || s.marks3 > 100) {
        std::cout << "Invalid input. Enter 0-100: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear leftover newline
    students.push_back(s);
    std::cout << "Student added successfully!\n";
}

void showAll(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students added yet.\n";
        return;
    }

    std::cout << std::left << std::setw(20) << "Name"
              << std::right << std::setw(8) << "Avg"
              << std::setw(8) << "Grade" << "\n";
    std::cout << "--------------------------------\n";

    for (const auto& s : students) {
        double avg = averageMarks(s);
        char grade = letterGrade(avg);

        std::cout << std::left << std::setw(20) << s.name
                  << std::right << std::setw(8) << std::fixed << std::setprecision(2) << avg
                  << std::setw(8) << grade << "\n";
    }
}

double averageMarks(const Student& s) {
    return (s.marks1 + s.marks2 + s.marks3) / 3.0;
}

char letterGrade(double avg) {
    if (avg >= 90) return 'A';
    if (avg >= 75) return 'B';
    if (avg >= 60) return 'C';
    if (avg >= 40) return 'D';
    return 'F';
}
