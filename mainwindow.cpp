#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "addbookdialog.h"

MainWindow::MainWindow(DatabaseManager &db, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , database(db)
{
    ui->setupUi(this);
    ui->passButton->setVisible(false);
    ui->failButton->setVisible(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ==================== MAIN SCREEN ====================

void MainWindow::on_bookQueueButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_itemQueueButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);

    ui->itemDisplay->setHtml("<h2>Random Question</h2><p>Who is the enemy of skibidi toilet?</p>");
}

// ==================== ITEM QUEUE ====================

void MainWindow::on_showAnswerButton_clicked()
{
    ui->passButton->setVisible(true);
    ui->failButton->setVisible(true);
    ui->showAnswerButton->setVisible(false);

    ui->itemDisplay->append("<hr>");
    ui->itemDisplay->append("<h2>The answer is:</h2><p>Cameraman</p>");
}

void MainWindow::on_backButtonItem_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void MainWindow::on_editButton_clicked()
{
    if(ui->itemDisplay->isReadOnly()){
        ui->itemDisplay->setReadOnly(false);
        ui->editButton->setText("Save");
    } else{
        ui->itemDisplay->setReadOnly(true);
        ui->editButton->setText("Edit");
    }
}


void MainWindow::on_passButton_clicked()
{
    ui->passButton->setVisible(false);
    ui->failButton->setVisible(false);
    ui->showAnswerButton->setVisible(true);
}


void MainWindow::on_failButton_clicked()
{
    ui->passButton->setVisible(false);
    ui->failButton->setVisible(false);
    ui->showAnswerButton->setVisible(true);
}

// ==================== BOOK QUEUE ====================

void MainWindow::on_backButtonBook_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void MainWindow::on_addBookButton_clicked()
{
    AddBookDialog dialog(this);
    if(dialog.exec() == QDialog::Accepted){
        database.addBook(dialog.bookTitle, dialog.bookAddress, dialog.bookPriority);
    }
}

