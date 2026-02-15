#include "Student.h"
#include <sstream>
#include <iomanip>

Student::Student() : id(0), name(""), age(0), gpa(0.0f), department("") {}

Student::Student(int id, const std::string& name, int age, float gpa, const std::string& department)
    : id(id), name(name), age(age), gpa(gpa), department(department) {}

void Student::display() const {
    std::cout << std::left 
              << std::setw(8) << id 
              << std::setw(25) << name 
              << std::setw(6) << age 
              << std::setw(8) << std::fixed << std::setprecision(2) << gpa 
              << std::setw(20) << department << std::endl;
}

std::string Student::toCSV() const {
    std::ostringstream oss;
    oss << id << "," << name << "," << age << "," << std::fixed << std::setprecision(2) << gpa << "," << department;
    return oss.str();
}

Student Student::fromCSV(const std::string& line) {
    std::istringstream iss(line);
    std::string token;
    Student student;
    
    // Read id
    if (std::getline(iss, token, ',')) {
        student.id = std::stoi(token);
    }
    
    // Read name
    if (std::getline(iss, token, ',')) {
        student.name = token;
    }
    
    // Read age
    if (std::getline(iss, token, ',')) {
        student.age = std::stoi(token);
    }
    
    // Read gpa
    if (std::getline(iss, token, ',')) {
        student.gpa = std::stof(token);
    }
    
    // Read department
    if (std::getline(iss, token)) {
        student.department = token;
    }
    
    return student;
}