#include "database_manager.h"
#include "mainwindow.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    DatabaseManager db{};
    if(!db.initialize("database.db")){
        QMessageBox::critical(nullptr, "Error", "Failed to initialize database");
        return -1;
    }

    MainWindow w(db);
    w.show();
    return a.exec();
}
