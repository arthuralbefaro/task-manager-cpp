#ifndef TASK_H
#define TASK_H

#include <string>
#include <ctime>

class Task
{
private:
    std::string title;
    bool completed;
    int priority;
    std::time_t createdAt;

public:
    Task(const std::string title, int priority);

    std::string getTitle() const;
    bool isCompleted() const;
    int getPriority() const;
    std::time_t getCreatedAt() const;

    void toggleCompleted();
};

#endif
