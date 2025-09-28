#include "database_manager.h"
#include <QDateTime>

DatabaseManager::DatabaseManager()
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::initialize(const QString &path)
{
    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_database.setDatabaseName(path);

    if (!m_database.open()) {
        qDebug() << "Failed to open database:" << m_database.lastError().text();
        return false;
    }

    QSqlQuery query(m_database);

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS concepts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE
        )
    )")) {
        qDebug() << "Failed to create concepts table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS books (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            status INTEGER NOT NULL DEFAULT 0 CHECK (status IN (0, 1, 2)),
            concept_id INTEGER NOT NULL DEFAULT 1,
            priority INTEGER NOT NULL DEFAULT 0,
            title TEXT NOT NULL,
            address TEXT NOT NULL,
            created_time INTEGER NOT NULL,
            next_review INTEGER NOT NULL,
            FOREIGN KEY (concept_id) REFERENCES concepts(id)
        )
    )")) {
        qDebug() << "Failed to create books table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS extracts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            parent_id INTEGER NOT NULL,
            parent_type INTEGER NOT NULL,
            status INTEGER NOT NULL DEFAULT 0 CHECK (status IN (0, 1, 2)),
            concept_id INTEGER NOT NULL DEFAULT 1,
            priority INTEGER NOT NULL DEFAULT 0,
            front TEXT NOT NULL,
            reference TEXT,
            created_time INTEGER NOT NULL,
            next_review INTEGER NOT NULL,
            FOREIGN KEY (concept_id) REFERENCES concepts(id),
            CHECK (parent_type IN (1, 2, 3))
        )
    )")) {
        qDebug() << "Failed to create extracts table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS cards (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            parent_id INTEGER NOT NULL,
            parent_type INTEGER NOT NULL,
            status INTEGER NOT NULL DEFAULT 0 CHECK (status IN (0, 1, 2)),
            concept_id INTEGER NOT NULL DEFAULT 1,
            priority INTEGER NOT NULL DEFAULT 0,
            front TEXT NOT NULL,
            back TEXT,
            reference TEXT,
            created_time INTEGER NOT NULL,
            next_review INTEGER NOT NULL,
            FOREIGN KEY (concept_id) REFERENCES concepts(id),
            CHECK (parent_type IN (1, 2, 3))
        )
    )")) {
        qDebug() << "Failed to create cards table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS book_history (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            book_id INTEGER NOT NULL,
            review_time INTEGER NOT NULL,
            FOREIGN KEY (book_id) REFERENCES books(id) ON DELETE CASCADE
        )
    )")) {
        qDebug() << "Failed to create book_history table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS extract_history (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            extract_id INTEGER NOT NULL,
            review_time INTEGER NOT NULL,
            FOREIGN KEY (extract_id) REFERENCES extracts(id) ON DELETE CASCADE
        )
    )")) {
        qDebug() << "Failed to create extract_history table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS card_history (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            card_id INTEGER NOT NULL,
            review_time INTEGER NOT NULL,
            FOREIGN KEY (card_id) REFERENCES cards(id) ON DELETE CASCADE
        )
    )")) {
        qDebug() << "Failed to create card_history table:" << query.lastError().text();
        return false;
    }

    // Insert default root concept if it doesn't exist
    if (!query.exec(R"(
        INSERT OR IGNORE INTO concepts (id, name) VALUES (1, 'Root')
    )")) {
        qDebug() << "Failed to insert root concept:" << query.lastError().text();
        return false;
    }

    qDebug() << "All tables created successfully";

    return true;
}

bool DatabaseManager::addBook(const QString &title, const QString &address, const int priority){
    QSqlQuery query(m_database);

    query.prepare(R"(
        INSERT INTO books (title, address, priority, created_time, next_review)
        VALUES (?, ?, ?, ?, ?)
    )");

    query.addBindValue(title);
    query.addBindValue(address);
    query.addBindValue(priority);

    qint64 currentTime = QDateTime::currentSecsSinceEpoch();

    query.addBindValue(currentTime);
    query.addBindValue(currentTime + 86400); // add a day

    if (!query.exec()) {
        qDebug() << "Failed to add a book:" << query.lastError().text();
        return false;
    }

    // TODO: book_history gets first inserted into on first review

    return true;
}

void DatabaseManager::close()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}
