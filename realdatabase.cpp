#include "realdatabase.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>


bool RealDatabase::init(const QString& dbPath) {
    if (QSqlDatabase::contains("dragon_db")){
        QSqlDatabase existing = QSqlDatabase::database("dragon_db");
        if (existing.isOpen()) {
            return true;
        }
    }

    QSqlDatabase db = QSqlDatabase:: addDatabase("QSQLITE", "dragon_db");
    db.setDatabaseName(dbPath);

    if (!db.open()) {
        qWarning() << "Failed to open SQLite database:" << db.lastError().text();
        return false;
    }

    QSqlQuery pragmaQuery(db);
    if (!pragmaQuery.exec("PRAGMA foreign_keys = ON;")) {
        qWarning() << "Failed to enable foreign keys:" << pragmaQuery.lastError().text();
        return false;
    }
    return true;
}

QSqlDatabase RealDatabase::database() {
    return QSqlDatabase::database("dragon_db");
}
