#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

class Student {
private:
    int id;
    std::string name;
    int age;
    float gpa;
    std::string department;

public:
    // Constructors
    Student();
    Student(int id, const std::string& name, int age, float gpa, const std::string& department);

    // Getters
    int getId() const { return id; }
    std::string getName() const { return name; }
    int getAge() const { return age; }
    float getGpa() const { return gpa; }
    std::string getDepartment() const { return department; }

    // Setters
    void setId(int id) { this->id = id; }
    void setName(const std::string& name) { this->name = name; }
    void setAge(int age) { this->age = age; }
    void setGpa(float gpa) { this->gpa = gpa; }
    void setDepartment(const std::string& department) { this->department = department; }

    // Display
    void display() const;
    
    // CSV format
    std::string toCSV() const;
    static Student fromCSV(const std::string& line);
};

#endif // STUDENT_H