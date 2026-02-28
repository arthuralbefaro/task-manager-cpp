#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    loadTasks();
    refreshList();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::refreshList(int mode)
{
    ui->taskList->clear();

    QString search = ui->searchInput->text().toLower();

    for (const Task& task : tasks)
    {
        if (mode == 1 && task.isCompleted())
            continue;

        if (mode == 2 && !task.isCompleted())
            continue;

        QString title = QString::fromStdString(task.getTitle());

        if (!search.isEmpty() &&
            !title.toLower().contains(search))
            continue;

        QString priorityText;

        if (task.getPriority() == 1)
            priorityText = "[Baixa]";
        else if (task.getPriority() == 2)
            priorityText = "[Média]";
        else
            priorityText = "[Alta]";

        QString text = priorityText + " " + title;

        if (task.isCompleted())
            text = "✔ " + text;

        ui->taskList->addItem(text);
    }

    updateProgress();
    updateStats();
}

void MainWindow::on_addButton_clicked()
{
    QString title = ui->taskInput->text();

    if (title.isEmpty())
        return;

    int priority = ui->priorityBox->currentIndex() + 1;

    Task task(title.toStdString(), priority);
    tasks.push_back(task);

    ui->taskInput->clear();

    saveTasks();
    refreshList();
}

void MainWindow::on_removeButton_clicked()
{
    int row = ui->taskList->currentRow();

    if (row < 0 || row >= tasks.size())
        return;

    tasks.erase(tasks.begin() + row);

    saveTasks();
    refreshList();
}

void MainWindow::on_completeButton_clicked()
{
    int row = ui->taskList->currentRow();

    if (row < 0 || row >= tasks.size())
        return;

    tasks[row].toggleCompleted();

    saveTasks();
    refreshList();
}

void MainWindow::updateProgress()
{
    int total = tasks.size();
    int completed = 0;

    for (const auto& task : tasks)
        if (task.isCompleted())
            completed++;

    int percent = 0;

    if (total > 0)
        percent = (completed * 100) / total;

    ui->progressBar->setValue(percent);
}

void MainWindow::updateStats()
{
    int total = tasks.size();
    int completed = 0;

    for (const auto& task : tasks)
        if (task.isCompleted())
            completed++;

    int pending = total - completed;

    QString text = QString("Total: %1 | Concluídas: %2 | Pendentes: %3")
                       .arg(total)
                       .arg(completed)
                       .arg(pending);

    // ⚠ Se der erro aqui, você NÃO criou o QLabel no Designer
    ui->statsLabel->setText(text);
}

void MainWindow::saveTasks()
{
    QFile file("tasks.txt");

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);

    for (const Task& task : tasks)
    {
        out << QString::fromStdString(task.getTitle()) << "|"
            << task.getPriority() << "|"
            << task.isCompleted() << "\n";
    }

    file.close();
}

void MainWindow::loadTasks()
{
    QFile file("tasks.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);

    while (!in.atEnd())
    {
        QString line = in.readLine();

        QStringList parts = line.split("|");

        if (parts.size() < 3)
            continue;

        QString title = parts[0];
        int priority = parts[1].toInt();
        bool completed = parts[2].toInt();

        Task task(title.toStdString(), priority);

        if (completed)
            task.toggleCompleted();

        tasks.push_back(task);
    }

    file.close();
}
