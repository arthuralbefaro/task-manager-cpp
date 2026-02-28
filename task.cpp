#include "task.h"

Task::Task(const std::string title, int priority)
    : title(title), completed(false), priority(priority)
{
    createdAt = std::time(nullptr);
}

std::string Task::getTitle() const
{
    return title;
}

bool Task::isCompleted() const
{
    return completed;
}

int Task::getPriority() const
{
    return priority;
}

std::time_t Task::getCreatedAt() const
{
    return createdAt;
}

void Task::toggleCompleted()
{
    completed = !completed;
}
