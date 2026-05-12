#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <string>

struct Student {
    int id;
    std::string name;
    int age;
    std::string grade;
};

const std::string filename = "students.dat";

void pause() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::vector<Student> loadStudents() {
    std::vector<Student> students;
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        return students;
    }

    while (inFile.peek() != EOF) {
        Student s;
        int nameLength;
        inFile.read(reinterpret_cast<char*>(&s.id), sizeof(s.id));
        inFile.read(reinterpret_cast<char*>(&s.age), sizeof(s.age));
        inFile.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
        s.name.resize(nameLength);
        inFile.read(&s.name[0], nameLength);
        int gradeLength;
        inFile.read(reinterpret_cast<char*>(&gradeLength), sizeof(gradeLength));
        s.grade.resize(gradeLength);
        inFile.read(&s.grade[0], gradeLength);

        if (inFile) {
            students.push_back(s);
        }
    }

    return students;
}

void saveStudents(const std::vector<Student>& students) {
    std::ofstream outFile(filename, std::ios::binary | std::ios::trunc);
    for (const Student& s : students) {
        int nameLength = static_cast<int>(s.name.size());
        int gradeLength = static_cast<int>(s.grade.size());
        outFile.write(reinterpret_cast<const char*>(&s.id), sizeof(s.id));
        outFile.write(reinterpret_cast<const char*>(&s.age), sizeof(s.age));
        outFile.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
        outFile.write(s.name.data(), nameLength);
        outFile.write(reinterpret_cast<const char*>(&gradeLength), sizeof(gradeLength));
        outFile.write(s.grade.data(), gradeLength);
    }
}

bool idExists(const std::vector<Student>& students, int id) {
    for (const Student& s : students) {
        if (s.id == id) {
            return true;
        }
    }
    return false;
}

void addStudent(std::vector<Student>& students) {
    Student s;
    std::cout << "Enter student ID: ";
    std::cin >> s.id;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid ID. Operation canceled.\n";
        return;
    }

    if (idExists(students, s.id)) {
        std::cout << "A student with that ID already exists.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter student name: ";
    std::getline(std::cin, s.name);
    std::cout << "Enter student age: ";
    std::cin >> s.age;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter student grade: ";
    std::getline(std::cin, s.grade);

    students.push_back(s);
    saveStudents(students);
    std::cout << "Student added successfully.\n";
}

void displayStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No student records found.\n";
        return;
    }

    std::cout << std::left << std::setw(10) << "ID"
              << std::setw(25) << "Name"
              << std::setw(10) << "Age"
              << std::setw(10) << "Grade" << "\n";
    std::cout << std::string(55, '-') << "\n";
    for (const Student& s : students) {
        std::cout << std::left << std::setw(10) << s.id
                  << std::setw(25) << s.name
                  << std::setw(10) << s.age
                  << std::setw(10) << s.grade << "\n";
    }
}

void updateStudent(std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No student records to update.\n";
        return;
    }

    int id;
    std::cout << "Enter the ID of the student to update: ";
    std::cin >> id;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid ID. Operation canceled.\n";
        return;
    }

    bool found = false;
    for (Student& s : students) {
        if (s.id == id) {
            found = true;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Enter new name (leave blank to keep current): ";
            std::string name;
            std::getline(std::cin, name);
            if (!name.empty()) {
                s.name = name;
            }
            std::cout << "Enter new age (0 to keep current): ";
            int age;
            std::cin >> age;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (age > 0) {
                s.age = age;
            }
            std::cout << "Enter new grade (leave blank to keep current): ";
            std::string grade;
            std::getline(std::cin, grade);
            if (!grade.empty()) {
                s.grade = grade;
            }
            saveStudents(students);
            std::cout << "Student updated successfully.\n";
            break;
        }
    }

    if (!found) {
        std::cout << "Student ID not found.\n";
    }
}

void deleteStudent(std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No student records to delete.\n";
        return;
    }

    int id;
    std::cout << "Enter the ID of the student to delete: ";
    std::cin >> id;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid ID. Operation canceled.\n";
        return;
    }

    auto it = std::remove_if(students.begin(), students.end(), [id](const Student& s) {
        return s.id == id;
    });

    if (it == students.end()) {
        std::cout << "Student ID not found.\n";
        return;
    }

    students.erase(it, students.end());
    saveStudents(students);
    std::cout << "Student deleted successfully.\n";
}

void showMenu() {
    std::cout << "\n=== Student Management System ===\n";
    std::cout << "1. Add student\n";
    std::cout << "2. Update student\n";
    std::cout << "3. Delete student\n";
    std::cout << "4. Display all students\n";
    std::cout << "5. Exit\n";
    std::cout << "Choose an option: ";
}

int main() {
    std::vector<Student> students = loadStudents();
    bool running = true;

    while (running) {
        showMenu();
        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addStudent(students);
                pause();
                break;
            case 2:
                updateStudent(students);
                pause();
                break;
            case 3:
                deleteStudent(students);
                pause();
                break;
            case 4:
                displayStudents(students);
                pause();
                break;
            case 5:
                running = false;
                std::cout << "Exiting program. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid option, please choose between 1 and 5.\n";
                pause();
                break;
        }
    }

    return 0;
}
