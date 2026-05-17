#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QJsonObject>

class Task
{
public:
    explicit Task(const QString& name);
    explicit Task(const QJsonObject& json);

    QString name() const;
    bool isDone() const;

    void setName(const QString& name);
    void setDone(bool isDone);

    void printTask();
    QJsonObject taskToJson() const;

private :
    QString name_;
    bool isDone_;


};

#endif // TASK_H
