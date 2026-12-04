#ifndef REALDATABASE_H
#define REALDATABASE_H

#include "menuitem.h"
#include "user.h"
#include "order.h"
#include <QList>
#include <QMap>
#include <QSqlDatabase>
#include <QString>
//Fake Database Stuff vv
class UserDatabase {
public:
    static QList<User*> users;
    static void add_user(User* user);
    static void cleanup();
};

class MenuDatabase {
public:
    static QList<MenuItem*> menu_items;
    static void cleanup();
};

class IngredientDatabase {
public:
    static QMap<QString, uint> ingredients;
    static void cleanup();
};
//Fake Database Stuff ^^
class RealDatabase {
public:
    static bool init(const QString& dbPath = "dragonEndPOS.sqlite3");
    static QSqlDatabase database();

    // loaders
    static bool loadAll();
    static bool loadUsers();
    static bool loadIngredients();
    static bool loadMenuItems();
    static bool loadOrders();

    // store data in database
    static bool storeOrder(Order* order);
    static bool updateOrderStatus(uint id, OrderStatus status);
    static bool updateCustomerCreditBalance(CustomerUser* customer, float amount);
    static bool updateCustomerPointBalance(CustomerUser* customer, uint amount);
};

#endif // REALDATABASE_H
