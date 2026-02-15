#include "RecordManager.h"
#include <iostream>
#include <limits>
#include <string>

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayMenu() {
    std::cout << "\n========== Student Record Manager ==========\n";
    std::cout << "1.  Add Student\n";
    std::cout << "2.  Delete Student\n";
    std::cout << "3.  Update Student\n";
    std::cout << "4.  Search by ID\n";
    std::cout << "5.  Search by Name\n";
    std::cout << "6.  Sort Records\n";
    std::cout << "7.  List All Students\n";
    std::cout << "8.  Save to File\n";
    std::cout << "9.  Load from File\n";
    std::cout << "10. Clear All Records\n";
    std::cout << "0.  Exit\n";
    std::cout << "============================================\n";
    std::cout << "Enter choice: ";
}

void addStudent(RecordManager& manager) {
    int id, age;
    float gpa;
    std::string name, department;
    
    std::cout << "\n--- Add New Student ---\n";
    
    std::cout << "Enter ID: ";
    while (!(std::cin >> id) || id <= 0) {
        std::cout << "Invalid ID. Please enter a positive integer: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    
    std::cout << "Enter Name: ";
    std::getline(std::cin, name);
    
    std::cout << "Enter Age: ";
    while (!(std::cin >> age) || age < 1 || age > 150) {
        std::cout << "Invalid age. Enter age (1-150): ";
        clearInputBuffer();
    }
    clearInputBuffer();
    
    std::cout << "Enter GPA (0.0-4.0): ";
    while (!(std::cin >> gpa) || gpa < 0.0f || gpa > 4.0f) {
        std::cout << "Invalid GPA. Enter GPA (0.0-4.0): ";
        clearInputBuffer();
    }
    clearInputBuffer();
    
    std::cout << "Enter Department: ";
    std::getline(std::cin, department);
    
    Student student(id, name, age, gpa, department);
    
    if (manager.addStudent(student)) {
        std::cout << "✓ Student added successfully!\n";
    } else {
        std::cout << "✗ Failed to add student. ID already exists.\n";
    }
}

void deleteStudent(RecordManager& manager) {
    int id;
    std::cout << "\n--- Delete Student ---\n";
    std::cout << "Enter Student ID to delete: ";
    
    if (!(std::cin >> id)) {
        std::cout << "Invalid input.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    if (manager.deleteStudent(id)) {
        std::cout << "✓ Student deleted successfully!\n";
    } else {
        std::cout << "✗ Student not found.\n";
    }
}

void updateStudent(RecordManager& manager) {
    int id;
    std::cout << "\n--- Update Student ---\n";
    std::cout << "Enter Student ID to update: ";
    
    if (!(std::cin >> id)) {
        std::cout << "Invalid input.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    Student* existing = manager.searchById(id);
    if (!existing) {
        std::cout << "✗ Student not found.\n";
        return;
    }
    
    std::cout << "Current details:\n";
    manager.displayHeader();
    existing->display();
    
    std::cout << "\nEnter new details (press Enter to keep current value):\n";
    
    std::string input;
    int newAge;
    float newGpa;
    std::string newName, newDept;
    
    std::cout << "Name [" << existing->getName() << "]: ";
    std::getline(std::cin, input);
    newName = input.empty() ? existing->getName() : input;
    
    std::cout << "Age [" << existing->getAge() << "]: ";
    std::getline(std::cin, input);
    newAge = input.empty() ? existing->getAge() : std::stoi(input);
    
    std::cout << "GPA [" << existing->getGpa() << "]: ";
    std::getline(std::cin, input);
    newGpa = input.empty() ? existing->getGpa() : std::stof(input);
    
    std::cout << "Department [" << existing->getDepartment() << "]: ";
    std::getline(std::cin, input);
    newDept = input.empty() ? existing->getDepartment() : input;
    
    Student updated(id, newName, newAge, newGpa, newDept);
    
    if (manager.updateStudent(id, updated)) {
        std::cout << "✓ Student updated successfully!\n";
    } else {
        std::cout << "✗ Update failed.\n";
    }
}

void searchById(RecordManager& manager) {
    int id;
    std::cout << "\n--- Search by ID ---\n";
    std::cout << "Enter Student ID: ";
    
    if (!(std::cin >> id)) {
        std::cout << "Invalid input.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    Student* student = manager.searchById(id);
    if (student) {
        std::cout << "\nStudent found:\n";
        manager.displayHeader();
        student->display();
    } else {
        std::cout << "✗ Student not found.\n";
    }
}

void searchByName(RecordManager& manager) {
    std::string name;
    std::cout << "\n--- Search by Name ---\n";
    std::cout << "Enter name (or partial name): ";
    std::getline(std::cin, name);
    
    auto results = manager.searchByName(name);
    
    if (results.empty()) {
        std::cout << "✗ No students found with that name.\n";
    } else {
        std::cout << "\nFound " << results.size() << " student(s):\n";
        manager.displayHeader();
        for (auto* student : results) {
            student->display();
        }
    }
}

void sortRecords(RecordManager& manager) {
    if (manager.isEmpty()) {
        std::cout << "No records to sort.\n";
        return;
    }
    
    int fieldChoice, algoChoice;
    
    std::cout << "\n--- Sort Records ---\n";
    std::cout << "Sort by:\n";
    std::cout << "1. ID\n";
    std::cout << "2. Name\n";
    std::cout << "3. GPA\n";
    std::cout << "Enter choice: ";
    
    if (!(std::cin >> fieldChoice) || fieldChoice < 1 || fieldChoice > 3) {
        std::cout << "Invalid choice.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    std::cout << "\nSorting algorithm:\n";
    std::cout << "1. Selection Sort (O(n²))\n";
    std::cout << "2. Quick Sort (O(n log n) average)\n";
    std::cout << "Enter choice: ";
    
    if (!(std::cin >> algoChoice) || algoChoice < 1 || algoChoice > 2) {
        std::cout << "Invalid choice.\n";
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    SortField field;
    switch (fieldChoice) {
        case 1: field = SortField::ID; break;
        case 2: field = SortField::NAME; break;
        case 3: field = SortField::GPA; break;
        default: return;
    }
    
    SortAlgorithm algo = (algoChoice == 1) ? SortAlgorithm::SELECTION_SORT : SortAlgorithm::QUICK_SORT;
    
    manager.sort(field, algo);
    std::cout << "✓ Records sorted successfully!\n";
}

void listAllStudents(RecordManager& manager) {
    if (manager.isEmpty()) {
        std::cout << "\nNo students found.\n";
        return;
    }
    
    int page = 1, pageSize = 10;
    char choice;
    
    do {
        std::cout << "\n";
        manager.listAll(page, pageSize);
        
        int totalPages = (manager.getStudentCount() + pageSize - 1) / pageSize;
        
        if (totalPages > 1) {
            std::cout << "\n[N]ext | [P]revious | [Q]uit: ";
            std::cin >> choice;
            clearInputBuffer();
            
            if (choice == 'N' || choice == 'n') {
                if (page < totalPages) page++;
            } else if (choice == 'P' || choice == 'p') {
                if (page > 1) page--;
            } else {
                break;
            }
        } else {
            break;
        }
    } while (true);
}

void saveToFile(RecordManager& manager) {
    std::string filename;
    std::cout << "\n--- Save to File ---\n";
    std::cout << "Enter filename (default: students.csv): ";
    std::getline(std::cin, filename);
    
    if (filename.empty()) {
        filename = "students.csv";
    }
    
    if (manager.saveToFile(filename)) {
        std::cout << "✓ Records saved to " << filename << " successfully!\n";
    } else {
        std::cout << "✗ Failed to save records.\n";
    }
}

void loadFromFile(RecordManager& manager) {
    std::string filename;
    std::cout << "\n--- Load from File ---\n";
    std::cout << "Enter filename (default: students.csv): ";
    std::getline(std::cin, filename);
    
    if (filename.empty()) {
        filename = "students.csv";
    }
    
    if (manager.loadFromFile(filename)) {
        std::cout << "✓ Records loaded from " << filename << " successfully!\n";
        std::cout << "Total students loaded: " << manager.getStudentCount() << "\n";
    } else {
        std::cout << "✗ Failed to load records. File may not exist.\n";
    }
}

int main() {
    RecordManager manager;
    int choice;
    
    std::cout << "Welcome to Student Record Manager!\n";
    std::cout << "Would you like to load existing data? (Y/N): ";
    char loadChoice;
    std::cin >> loadChoice;
    clearInputBuffer();
    
    if (loadChoice == 'Y' || loadChoice == 'y') {
        if (manager.loadFromFile("students.csv")) {
            std::cout << "✓ Loaded " << manager.getStudentCount() << " students.\n";
        }
    }
    
    while (true) {
        displayMenu();
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                addStudent(manager);
                break;
            case 2:
                deleteStudent(manager);
                break;
            case 3:
                updateStudent(manager);
                break;
            case 4:
                searchById(manager);
                break;
            case 5:
                searchByName(manager);
                break;
            case 6:
                sortRecords(manager);
                break;
            case 7:
                listAllStudents(manager);
                break;
            case 8:
                saveToFile(manager);
                break;
            case 9:
                loadFromFile(manager);
                break;
            case 10:
                manager.clear();
                std::cout << "✓ All records cleared.\n";
                break;
            case 0:
                std::cout << "\nSave before exiting? (Y/N): ";
                char saveChoice;
                std::cin >> saveChoice;
                if (saveChoice == 'Y' || saveChoice == 'y') {
                    manager.saveToFile("students.csv");
                    std::cout << "Records saved.\n";
                }
                std::cout << "Thank you for using Student Record Manager!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }
    
    return 0;
}