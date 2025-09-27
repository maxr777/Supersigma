#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "database_manager.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    DatabaseManager &database;

    MainWindow(DatabaseManager &db, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_bookQueueButton_clicked();

    void on_itemQueueButton_clicked();

    void on_showAnswerButton_clicked();

    void on_backButtonItem_clicked();

    void on_editButton_clicked();

    void on_passButton_clicked();

    void on_failButton_clicked();

    void on_backButtonBook_clicked();

    void on_addBookButton_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
