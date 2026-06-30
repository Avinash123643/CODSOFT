#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include <string>

struct UserTask {
    std::string title;
    bool isDone;
    std::string createdDate;
};

class TaskManager {
private:
    std::vector<UserTask> allTasks;

    void showAllTasks() const;
    std::string getCurrentDate() const;

public:
    TaskManager();
    void addNewTask();
    void showTasks() const;
    void markTaskDone();
    void deleteTask();
    void startApplication();
};

#endif