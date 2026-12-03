#ifndef REALDATABASE_H
#define REALDATABASE_H

#include <QSqlDatabase>
#include <QString>

class RealDatabase {
public:
    static bool init(const QString& dbPath = "dragonEndPOS.sqlite3");
    static QSqlDatabase database();
};

#endif // REALDATABASE_H
