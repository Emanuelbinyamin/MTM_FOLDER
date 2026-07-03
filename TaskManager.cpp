#include "TaskManager.h"

TaskManager::TaskManager() : workersCounter(0), nextTaskId(0) {
}

void TaskManager::assignTask(const string &personName, const Task &task) {
    int index = -1; // not found
    for (int i = 0; i < workersCounter; i++) {
        if (workers[i].getName() == personName) {
            index = i;
            break;
        }
    }
    if (index == -1 && workersCounter == MAX_PERSONS) {
        throw std::runtime_error("the person wasn't found and already have max workers, so can't add");
    }
    Task newTask(task.getPriority(), task.getType(), task.getDescription());
    newTask.setId(nextTaskId);
    if (index == -1) {
        workers[workersCounter] = Person(personName);
        workers[workersCounter].assignTask(newTask);
        // using the default operator= , because it was already initialized
        workersCounter++;
    } else {
        workers[index].assignTask(newTask);
    }
    nextTaskId++;
}

void TaskManager::completeTask(const string &personName) {
    int index = -1; // not found
    for (int i = 0; i < workersCounter; i++) {
        if (workers[i].getName() == personName) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        return;
    }
    workers[index].completeTask();
}

void TaskManager::bumpPriorityByType(TaskType type, int priority) {
    if (priority <= 0) {
        return;
    }
    // keeping changes in temp array, so if code reaches an exception it won't change only part of the workers tasks
    SortedList<Task> tempLists[MAX_PERSONS];
    for (int i = 0; i < workersCounter; i++) {
        for (const Task &task: workers[i].getTasks()) {
            if (task.getType() == type) {
                Task newTask(task.getPriority() + priority, task.getType(), task.getDescription());
                newTask.setId(task.getId());
                tempLists[i].insert(newTask);
                continue;
            }
            tempLists[i].insert(task);
        }
    }
    for (int i = 0; i < workersCounter; i++) {
        workers[i].setTasks(tempLists[i]);
    }
}

void TaskManager::printAllEmployees() const {
    for (int i = 0; i < workersCounter; i++) {
        std::cout << workers[i] << std::endl;
    }
}

void TaskManager::printAllTasks() const {
    SortedList<Task> allTasks = SortedList<Task>();
    for (int i = 0; i < workersCounter; i++) {
        for (const Task &task: workers[i].getTasks()) {
            allTasks.insert(task);
        }
    }
    for (const Task &task: allTasks) {
        std::cout << task << std::endl;
    }
}

void TaskManager::printTasksByType(TaskType type) const {
    SortedList<Task> allTypeTasks = SortedList<Task>();
    for (int i = 0; i < workersCounter; i++) {
        for (const Task &task: workers[i].getTasks()) {
            if (task.getType() == type) {
                allTypeTasks.insert(task);
            }
        }
    }
    for (const Task &task: allTypeTasks) {
        std::cout << task << std::endl;
    }
}
