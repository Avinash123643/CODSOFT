#ifndef TODOLIST_H
#define TODOLIST_H

#include <vector>
#include <string>

struct Task {
    std::string description;
    bool completed;
};

class ToDoList {
private:
    std::vector<Task> tasks;

    void displayTasks() const;

public:
    void addTask();
    void viewTasks() const;
    void markCompleted();
    void removeTask();
    void run();
};

#endif