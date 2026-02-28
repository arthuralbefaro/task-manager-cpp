#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include "task.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_removeButton_clicked();
    void on_completeButton_clicked();

private:
    Ui::MainWindow *ui;
    std::vector<Task> tasks;

    void refreshList(int mode = 0);
    void updateProgress();
    void updateStats();
    void saveTasks();
    void loadTasks();
};

#endif
