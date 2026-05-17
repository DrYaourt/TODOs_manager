#include "task.h"
#include <QString>
#include <QJsonObject>

Task::Task(const QString& name) : name_(name), isDone_(false)
{}

Task::Task(const QJsonObject& json) : name_(json["name"].toString()), isDone_(json["isDone"].toBool())
{}

// assesseurs
QString Task::name() const {return name_;}
bool Task::isDone() const {return isDone_;}

// mutateurs
void Task::setName(const QString& name) { name_ = name; }
void Task::setDone(bool done) { isDone_ = done; }

// methods
QJsonObject Task::taskToJson() const {
    QJsonObject task;
    task.insert("name", this->name());
    task.insert("isDone", this->isDone());
    return task;
}
