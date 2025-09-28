#ifndef ADDBOOKDIALOG_H
#define ADDBOOKDIALOG_H

#include <QDialog>

namespace Ui {
class AddBookDialog;
}

class AddBookDialog : public QDialog
{
    Q_OBJECT

public:
    QString bookTitle;
    QString bookAddress;
    int bookPriority;

    explicit AddBookDialog(QWidget *parent = nullptr);
    ~AddBookDialog();

private slots:
    void on_addBookButtonBox_accepted();

    void on_addBookButtonBox_rejected();

    void on_addBookPrioritySlider_valueChanged(int value);

private:
    Ui::AddBookDialog *ui;
};

#endif // ADDBOOKDIALOG_H
