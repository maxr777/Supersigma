#include "addbookdialog.h"
#include "ui_addbookdialog.h"

AddBookDialog::AddBookDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddBookDialog)
{
    ui->setupUi(this);
    ui->addBookPriorityValueLabel->setText("0");
}

AddBookDialog::~AddBookDialog()
{
    delete ui;
}

void AddBookDialog::on_addBookButtonBox_accepted()
{
    bookTitle = ui->addBookTitleInputField->toPlainText();
    bookAddress = ui->addBookAddressInputField->toPlainText();
    bookPriority = ui->addBookPrioritySlider->value();
}


void AddBookDialog::on_addBookButtonBox_rejected()
{

}


void AddBookDialog::on_addBookPrioritySlider_valueChanged(int value)
{
    ui->addBookPriorityValueLabel->setText(QString::number(value));
}

