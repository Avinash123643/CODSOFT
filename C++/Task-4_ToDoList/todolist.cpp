#include "taskmanager.h"
#include <iostream>
#include <iomanip>
#include <ctime>

TaskManager::TaskManager() {}

std::string TaskManager::getCurrentDate() const {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    return std::to_string(1900 + ltm->tm_year) + "-" + 
           std::to_string(1 + ltm->tm_mon) + "-" + 
           std::to_string(ltm->tm_mday);
}

void TaskManager::showAllTasks() const {
    std::cout << "\n=== MY TASK LIST ===\n";
    if (allTasks.empty()) {
        std::cout << "No tasks yet. Add some tasks!\n";
        return;
    }
    for (size_t i = 0; i < allTasks.size(); ++i) {
        std::cout << i + 1 << ". ";
        std::cout << (allTasks[i].isDone ? "[DONE] " : "[PENDING] ");
        std::cout << allTasks[i].title << "  (" << allTasks[i].createdDate << ")\n";
    }
}

void TaskManager::addNewTask() {
    std::string title;
    std::cout << "Enter new task title: ";
    std::cin.ignore();
    std::getline(std::cin, title);
    
    allTasks.push_back({title, false, getCurrentDate()});
    std::cout << "Task added successfully!\n";
}

void TaskManager::showTasks() const {
    showAllTasks();
}

void TaskManager::markTaskDone() {
    showAllTasks();
    if (allTasks.empty()) return;
    
    int num;
    std::cout << "Enter task number to mark as done: ";
    std::cin >> num;
    
    if (num > 0 && num <= allTasks.size()) {
        allTasks[num-1].isDone = true;
        std::cout << "Task marked as completed!\n";
    } else {
        std::cout << "Invalid task number!\n";
    }
}

void TaskManager::deleteTask() {
    showAllTasks();
    if (allTasks.empty()) return;
    
    int num;
    std::cout << "Enter task number to delete: ";
    std::cin >> num;
    
    if (num > 0 && num <= allTasks.size()) {
        allTasks.erase(allTasks.begin() + num - 1);
        std::cout << "Task deleted successfully!\n";
    } else {
        std::cout << "Invalid task number!\n";
    }
}

void TaskManager::startApplication() {
    std::cout << "=== Personal Task Manager ===\n";
    int option;
    
    while (true) {
        std::cout << "\n1. Add New Task\n2. View All Tasks\n3. Mark Task Done\n4. Delete Task\n5. Exit\n";
        std::cout << "Choose option: ";
        std::cin >> option;
        
        switch(option) {
            case 1: addNewTask(); break;
            case 2: showTasks(); break;
            case 3: markTaskDone(); break;
            case 4: deleteTask(); break;
            case 5: std::cout << "Goodbye! Stay productive!\n"; return;
            default: std::cout << "Invalid option. Try again.\n";
        }
    }
}