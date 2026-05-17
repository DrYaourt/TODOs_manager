#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->taskList->setCursor(Qt::PointingHandCursor);
    MainWindow::loadTask();
}

MainWindow::~MainWindow()
{
    MainWindow::saveTask();
    delete ui;
}

// SLOTS

void MainWindow::on_addTask_clicked()
{
    // Get task input text
    QString text = ui->taskInput->text();
    // Add the text to the widget list
    if (! text.isEmpty()) {
        MainWindow::addTask(text);
        MainWindow::addTaskToUI(m_tasks.back());
    }
}


void MainWindow::on_taskInput_returnPressed()
{
    // Get task input text
    QString text = ui->taskInput->text();
    // Add the text to the widget list
    if (! text.isEmpty()) {
        MainWindow::addTask(text);
        MainWindow::addTaskToUI(m_tasks.back());
    }
}


void MainWindow::on_deleteTask_clicked()
{
    int selected_row = ui->taskList->currentRow();
    if (selected_row != -1) {
        QListWidgetItem* item = ui->taskList->takeItem(selected_row);
        // <---- IMPORTANT : Free the widget pointer
        delete item;
        m_tasks.erase(m_tasks.begin() + selected_row);
    }
}


void MainWindow::on_deleteAll_clicked()
{
    // Remove all task in the widget list
    ui->taskList->clear();
    m_tasks.clear();
}

void MainWindow::on_taskList_itemChanged(QListWidgetItem *item)
{
    bool isChecked = item->checkState() == Qt::Checked;
    // change the task status
    int row = ui->taskList->row(item);
    m_tasks[row]->setDone(isChecked);
    // Strike the task if marked as "done" else remove the strike
    if (isChecked) {
        strikeTask(item);
    } else {
        unstrikeTask(item);
    }
}

// BUSINESS LOGIC & PERSISTENCE LAYER

void MainWindow::saveTask() {
    QFile save_file = QFile(m_saveFilePath);

    if (! save_file.open(QIODevice::WriteOnly)) {
        qWarning() << "[WARNING] -- mainwindow.cpp -- save_taskList(QJsonDocument json_doc) : Couldn't open save file";
        return;
    }

    save_file.write(QJsonDocument(MainWindow::tasksToJson()).toJson());
    save_file.close();
}

void MainWindow::loadTask() {
    QFile load_file = QFile(m_saveFilePath);

    if (! load_file.exists()) {
        qWarning() << "[WARNING] -- mainwindow.cpp -- MainWindow::load_json_taskList(QJsonDocument &json_doc) : No save file";
        return;
    }

    if (! load_file.open(QIODevice::ReadOnly)) {
        qWarning() << "[WARNING] -- mainwindow.cpp -- MainWindow::load_json_taskList(QJsonDocument &json_doc) : Couldn't open save file";
        return;
    }

    auto saveData = load_file.readAll();
    load_file.close();
    QJsonDocument doc = QJsonDocument::fromJson(saveData);
    QJsonArray jsonArray = doc.array();

    for (size_t i = 0; i < jsonArray.size(); ++i) {
        // Create task using the loaded information
        std::unique_ptr<Task> loaded_task = std::make_unique<Task>(jsonArray.at(i).toObject());
        // Add the task to the list
        m_tasks.push_back(std::move(loaded_task));
        // Create the associated item and make it checkable
        MainWindow::addTaskToUI(m_tasks.back());
    }
}

void MainWindow::addTask(const QString& title) {
    std::unique_ptr<Task> new_task = std::make_unique<Task>(title);
    m_tasks.push_back(std::move(new_task));
    ui->taskInput->clear();
}

QJsonArray MainWindow::tasksToJson() {
    QJsonArray json_taskList;
    // Ligne de debug à insérer :
    //qDebug() << "[DEBUG] m_tasks size before saving:" << m_tasks.size();
    for (size_t i = 0; i < m_tasks.size(); ++i) {
        //qDebug() << "   -> Task in vector:" << m_tasks[i]->name() << "| Done:" << m_tasks[i]->isDone();
        json_taskList.append(m_tasks.at(i)->taskToJson());
    }
    return json_taskList;
}

// UI LOGIC

void MainWindow::addTaskToUI(const std::unique_ptr<Task>& task) {
    bool isDone = task->isDone();
    // Create the associated item and render it checkable
    QListWidgetItem* item = new QListWidgetItem(task->name(), ui->taskList);
    item->setFlags(item->flags() | Qt::ItemIsUserCheckable);

    // Block signal to avoid loop
    ui->taskList->blockSignals(true);
    item->setCheckState(isDone ? Qt::Checked : Qt::Unchecked);
    ui->taskList->blockSignals(false);

    // Synchronize the appearance
    if (isDone) {
        strikeTask(item);
    } else {
        unstrikeTask(item);
    }
}


void MainWindow::strikeTask(QListWidgetItem *item) {
    QFont task_font = item->font();
    task_font.setStrikeOut(true);
    item->setFont(task_font);
    item->setForeground(Qt::gray);
}

void MainWindow::unstrikeTask(QListWidgetItem *item) {
    QFont task_font = item->font();
    task_font.setStrikeOut(false);
    item->setFont(task_font);
    item->setForeground(Qt::black);
}
