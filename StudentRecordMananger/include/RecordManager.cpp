#include "RecordManager.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <iomanip>

// CRUD Operations
bool RecordManager::addStudent(const Student& student) {
    for (const auto& s : students) {
        if (s.getId() == student.getId()) {
            return false;
        }
    }
    students.push_back(student);
    return true;
}

bool RecordManager::deleteStudent(int id) {
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->getId() == id) {
            students.erase(it);
            return true;
        }
    }
    return false;
}

bool RecordManager::updateStudent(int id, const Student& updatedStudent) {
    for (auto& student : students) {
        if (student.getId() == id) {
            student = updatedStudent;
            return true;
        }
    }
    return false;
}

// Search Operations
Student* RecordManager::searchById(int id) {
    for (auto& student : students) {
        if (student.getId() == id) {
            return &student;
        }
    }
    return nullptr;
}

Student* RecordManager::binarySearchById(int id) {
    int left = 0;
    int right = students.size() - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (students[mid].getId() == id) {
            return &students[mid];
        }
        
        if (students[mid].getId() < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return nullptr;
}

std::vector<Student*> RecordManager::searchByName(const std::string& name) {
    std::vector<Student*> results;
    for (auto& student : students) {
        if (student.getName().find(name) != std::string::npos) {
            results.push_back(&student);
        }
    }
    return results;
}

// Display Operations
void RecordManager::displayHeader() const {
    std::cout << std::string(75, '-') << std::endl;
    std::cout << std::left 
              << std::setw(8) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(6) << "Age" 
              << std::setw(8) << "GPA" 
              << std::setw(20) << "Department" << std::endl;
    std::cout << std::string(75, '-') << std::endl;
}

void RecordManager::listAll(int page, int pageSize) const {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    
    int totalPages = (students.size() + pageSize - 1) / pageSize;
    if (page < 1 || page > totalPages) {
        std::cout << "Invalid page number. Total pages: " << totalPages << std::endl;
        return;
    }
    
    int startIdx = (page - 1) * pageSize;
    int endIdx = std::min(startIdx + pageSize, static_cast<int>(students.size()));
    
    displayHeader();
    for (int i = startIdx; i < endIdx; ++i) {
        students[i].display();
    }
    std::cout << std::string(75, '-') << std::endl;
    std::cout << "Page " << page << " of " << totalPages 
              << " (Total: " << students.size() << " students)" << std::endl;
}

// Selection Sort Implementations
void RecordManager::selectionSortById(std::vector<Student>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].getId() < arr[minIdx].getId()) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            std::swap(arr[i], arr[minIdx]);
        }
    }
}

void RecordManager::selectionSortByName(std::vector<Student>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].getName() < arr[minIdx].getName()) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            std::swap(arr[i], arr[minIdx]);
        }
    }
}

void RecordManager::selectionSortByGpa(std::vector<Student>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].getGpa() > arr[maxIdx].getGpa()) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            std::swap(arr[i], arr[maxIdx]);
        }
    }
}

// QuickSort Implementations
int RecordManager::partitionById(std::vector<Student>& arr, int low, int high) {
    int pivot = arr[high].getId();
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j].getId() < pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

int RecordManager::partitionByName(std::vector<Student>& arr, int low, int high) {
    std::string pivot = arr[high].getName();
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j].getName() < pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

int RecordManager::partitionByGpa(std::vector<Student>& arr, int low, int high) {
    float pivot = arr[high].getGpa();
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j].getGpa() > pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void RecordManager::quickSortById(std::vector<Student>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionById(arr, low, high);
        quickSortById(arr, low, pi - 1);
        quickSortById(arr, pi + 1, high);
    }
}

void RecordManager::quickSortByName(std::vector<Student>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionByName(arr, low, high);
        quickSortByName(arr, low, pi - 1);
        quickSortByName(arr, pi + 1, high);
    }
}

void RecordManager::quickSortByGpa(std::vector<Student>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionByGpa(arr, low, high);
        quickSortByGpa(arr, low, pi - 1);
        quickSortByGpa(arr, pi + 1, high);
    }
}

void RecordManager::sort(SortField field, SortAlgorithm algorithm) {
    if (students.empty()) return;
    
    if (algorithm == SortAlgorithm::SELECTION_SORT) {
        switch (field) {
            case SortField::ID:
                selectionSortById(students);
                break;
            case SortField::NAME:
                selectionSortByName(students);
                break;
            case SortField::GPA:
                selectionSortByGpa(students);
                break;
        }
    } else {
        switch (field) {
            case SortField::ID:
                quickSortById(students, 0, students.size() - 1);
                break;
            case SortField::NAME:
                quickSortByName(students, 0, students.size() - 1);
                break;
            case SortField::GPA:
                quickSortByGpa(students, 0, students.size() - 1);
                break;
        }
    }
}

// File Operations
bool RecordManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << "ID,Name,Age,GPA,Department\n";
    
    for (const auto& student : students) {
        file << student.toCSV() << "\n";
    }
    
    file.close();
    return true;
}

bool RecordManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    students.clear();
    std::string line;
    
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        if (!line.empty()) {
            try {
                Student student = Student::fromCSV(line);
                students.push_back(student);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing line: " << line << std::endl;
            }
        }
    }
    
    file.close();
    return true;
}