#include "todolist.h"
#include <iostream>
#include <iomanip>

void ToDoList::displayTasks() const {
    std::cout << "\n=== To-Do List ===\n";
    if (tasks.empty()) {
        std::cout << "No tasks available.\n";
        return;
    }
    for (size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". " 
                  << (tasks[i].completed ? "[✓] " : "[ ] ") 
                  << tasks[i].description << std::endl;
    }
}

void ToDoList::addTask() {
    std::string desc;
    std::cout << "Enter task description: ";
    std::cin.ignore();
    std::getline(std::cin, desc);
    tasks.push_back({desc, false});
    std::cout << "Task added!\n";
}

void ToDoList::viewTasks() const {
    displayTasks();
}

void ToDoList::markCompleted() {
    displayTasks();
    if (tasks.empty()) return;
    int index;
    std::cout << "Enter task number to complete: ";
    std::cin >> index;
    if (index > 0 && index <= tasks.size()) {
        tasks[index-1].completed = true;
        std::cout << "Task marked completed!\n";
    } else {
        std::cout << "Invalid number!\n";
    }
}

void ToDoList::removeTask() {
    displayTasks();
    if (tasks.empty()) return;
    int index;
    std::cout << "Enter task number to remove: ";
    std::cin >> index;
    if (index > 0 && index <= tasks.size()) {
        tasks.erase(tasks.begin() + index - 1);
        std::cout << "Task removed!\n";
    } else {
        std::cout << "Invalid number!\n";
    }
}

void ToDoList::run() {
    int choice;
    std::cout << "=== To-Do List Manager ===\n";
    while (true) {
        std::cout << "\n1. Add Task\n2. View Tasks\n3. Mark Completed\n4. Remove Task\n5. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch(choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: markCompleted(); break;
            case 4: removeTask(); break;
            case 5: std::cout << "Goodbye!\n"; return;
            default: std::cout << "Invalid choice!\n";
        }
    }
}