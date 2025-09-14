#include <iostream>
#include <vector>
#include <string>

class Student {
public:
    Student(int id, std::string name, char grade)
        : id(id), name(name), grade(grade) {}

    int getId() const { return id; }
    std::string getName() const { return name; }
    char getGrade() const { return grade; }

    void displayDetails() const {
        std::cout << "Student ID: " << id << "\nName: " << name << "\nGrade: " << grade << std::endl;
    }

private:
    int id;
    std::string name;
    char grade;
};

class StudentManager {
public:
    void addStudent(const Student& student) {
        students.push_back(student);
        std::cout << "Student added successfully." << std::endl;
    }

    void removeStudent(int id) {
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->getId() == id) {
                students.erase(it);
                std::cout << "Student removed successfully." << std::endl;
                return;
            }
        }
        std::cout << "Student not found!" << std::endl;
    }

    void displayStudents() const {
        for (const auto& student : students) {
            student.displayDetails();
            std::cout << "---------------------" << std::endl;
        }
    }

private:
    std::vector<Student> students;
};

int main() {
    StudentManager manager;
    Student student1(1, "Adrash ", 'A');
    Student student2(2, "Priyanshu", 'B');
     Student student3(3, "ankit", 'c');
     Student student4(4, "raj", 'D');
     Student student5(5, "sajeet", 'E');
     Student student6(6, "niraj", 'F');
     Student student7(7, "suraj", 'G');

    manager.addStudent(student1);
    manager.addStudent(student2);
    manager.addStudent(student3);
    manager.addStudent(student4);
    manager.addStudent(student5);
    manager.addStudent(student6);
    manager.addStudent(student7);

    std::cout << "\nDisplaying all students:" << std::endl;
    manager.displayStudents();

    std::cout << "\nRemoving student with ID 7:" << std::endl;
    manager.removeStudent(7);
    manager.displayStudents();

    return 0;
}
