#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "task.h"

#include <QMainWindow>
#include <vector>
#include <memory>
#include <QDebug>
#include <QListWidgetItem>
#include <QJsonArray>
#include <QJsonDocument>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addTask_clicked();
    void on_taskInput_returnPressed();
    void on_deleteTask_clicked();
    void on_deleteAll_clicked();
    void on_taskList_itemChanged(QListWidgetItem *item);

private:
    // Businness Logic & Persistence
    void saveTask();
    void loadTask();
    void addTask(const QString& title);
    QJsonArray tasksToJson();
    // UI Logic
    void addTaskToUI(const std::unique_ptr<Task> &task);
    void strikeTask(QListWidgetItem *item);
    void unstrikeTask(QListWidgetItem *item);

    Ui::MainWindow *ui;
    std::vector<std::unique_ptr<Task>> m_tasks;
    const QString m_saveFilePath = "save.json";
};
#endif // MAINWINDOW_H
