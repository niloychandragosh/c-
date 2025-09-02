
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

class Student {
private:
    int id;
    string name;
    int age;
    string course;
    double gpa;

public:
    Student(int id, string name, int age, string course, double gpa) {
        this->id = id;
        this->name = name;
        this->age = age;
        this->course = course;
        this->gpa = gpa;
    }

    int getId() { return id; }
    string getName() { return name; }
    int getAge() { return age; }
    string getCourse() { return course; }
    double getGpa() { return gpa; }

    void setName(string n) { name = n; }
    void setAge(int a) { age = a; }
    void setCourse(string c) { course = c; }
    void setGpa(double g) { gpa = g; }

    void display() {
        cout << "ID: " << id << " | Name: " << name << " | Age: " << age
             << " | Course: " << course << " | GPA: " << gpa << endl;
    }
};

class StudentManagement {
private:
    vector<Student> students;

public:
    void addStudent() {
        int id, age;
        string name, course;
        double gpa;

        cout << "Enter Student ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Student Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Course: ";
        getline(cin, course);

        cout << "Enter GPA: ";
        cin >> gpa;

        students.push_back(Student(id, name, age, course, gpa));
        cout << "Student added successfully!\n";
    }

    void displayAll() {
        if (students.empty()) {
            cout << "No students found!\n";
            return;
        }
        cout << "==== Student List ====\n";
        for (auto &s : students) {
            s.display();
        }
    }

    void searchById() {
        int id;
        cout << "Enter Student ID to search: ";
        cin >> id;
        for (auto &s : students) {
            if (s.getId() == id) {
                s.display();
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void updateStudent() {
        int id;
        cout << "Enter Student ID to update: ";
        cin >> id;
        for (auto &s : students) {
            if (s.getId() == id) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                string name, course;
                int age;
                double gpa;

                cout << "Enter New Name: ";
                getline(cin, name);
                cout << "Enter New Age: ";
                cin >> age;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter New Course: ";
                getline(cin, course);
                cout << "Enter New GPA: ";
                cin >> gpa;

                s.setName(name);
                s.setAge(age);
                s.setCourse(course);
                s.setGpa(gpa);

                cout << "Student updated successfully!\n";
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void deleteStudent() {
        int id;
        cout << "Enter Student ID to delete: ";
        cin >> id;
        auto it = remove_if(students.begin(), students.end(),
                            [id](Student &s) { return s.getId() == id; });
        if (it != students.end()) {
            students.erase(it, students.end());
            cout << "Student deleted successfully!\n";
        } else {
            cout << "Student not found!\n";
        }
    }
};

int main() {
    StudentManagement sm;
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by ID\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: sm.addStudent(); break;
            case 2: sm.displayAll(); break;
            case 3: sm.searchById(); break;
            case 4: sm.updateStudent(); break;
            case 5: sm.deleteStudent(); break;
            case 0: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice! Try again.\n"; break;
        }
    } while (choice != 0);

    return 0;
}
