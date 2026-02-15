#ifndef RECORD_MANAGER_H
#define RECORD_MANAGER_H

#include "Student.h"
#include <vector>
#include <string>

enum class SortField {
    ID,
    NAME,
    GPA
};

enum class SortAlgorithm {
    SELECTION_SORT,
    QUICK_SORT
};

class RecordManager {
private:
    std::vector<Student> students;
    
    // Sorting helper functions
    void selectionSortById(std::vector<Student>& arr);
    void selectionSortByName(std::vector<Student>& arr);
    void selectionSortByGpa(std::vector<Student>& arr);
    
    void quickSortById(std::vector<Student>& arr, int low, int high);
    void quickSortByName(std::vector<Student>& arr, int low, int high);
    void quickSortByGpa(std::vector<Student>& arr, int low, int high);
    
    int partitionById(std::vector<Student>& arr, int low, int high);
    int partitionByName(std::vector<Student>& arr, int low, int high);
    int partitionByGpa(std::vector<Student>& arr, int low, int high);

public:
    // CRUD operations
    bool addStudent(const Student& student);
    bool deleteStudent(int id);
    bool updateStudent(int id, const Student& updatedStudent);
    
    // Search operations
    Student* searchById(int id);
    Student* binarySearchById(int id); // Requires sorted by ID
    std::vector<Student*> searchByName(const std::string& name);
    
    // List operations
    void listAll(int page = 1, int pageSize = 10) const;
    void displayHeader() const;
    
    // Sort operations
    void sort(SortField field, SortAlgorithm algorithm);
    
    // File operations
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    
    // Utility
    int getStudentCount() const { return students.size(); }
    bool isEmpty() const { return students.empty(); }
    void clear() { students.clear(); }
};

#endif // RECORD_MANAGER_H