#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>
#include <QString>
#include <QDebug>

class DatabaseManager
{
public:
    QSqlDatabase m_database;

    DatabaseManager();
    ~DatabaseManager();

    bool initialize(const QString &path);
    void close();
};

#endif
