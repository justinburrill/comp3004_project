#include "realdatabase.h"
#include "user.h"
#include "ingredients.h"
#include "menuitem.h"
#include "order.h"
#include "orderqueue.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QMap>
#include <QDebug>
#include <algorithm>

// Fake Database stuff vv
void UserDatabase::add_user(User *user) {
    users.push_back(user);
}

void UserDatabase::cleanup() {
    qDeleteAll(users);
    users.clear();
}

void IngredientDatabase::cleanup() {
    ingredients.clear();
}

void MenuDatabase::cleanup() {
    qDeleteAll(menu_items);
    menu_items.clear();
}
// Fake Database Stuff ^^

bool RealDatabase::init(const QString& dbPath) {
    if (QSqlDatabase::contains("dragon_db")) {
        QSqlDatabase existing = QSqlDatabase::database("dragon_db");
        if (existing.isOpen()) {
            return true;
        }
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "dragon_db");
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

bool RealDatabase::loadAll() {
    return loadUsers() && loadIngredients() && loadMenuItems() && loadOrders();
}

bool RealDatabase::loadUsers() {
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        return false;
    }
    UserDatabase::cleanup();

    QSqlQuery query(db);
    if (!query.exec("SELECT id, name, username, user_type, "
                    "email, home_address, loyalty_points_balance, credit_balance "
                    "FROM users ORDER BY id ASC;")) {
        qWarning() << "loadUsers failed:" << query.lastError().text();
        return false;
    }

    while (query.next()) {
        const QString name = query.value("name").toString();
        const QString username = query.value("username").toString();
        const QString userType = query.value("user_type").toString();
        const uint id = query.value("id").toUInt();
        User* u = nullptr;

        if (userType == "Customer") {
            const QString email = query.value("email").toString();
            const QString homeAddress = query.value("home_address").toString();
            const uint pointsBalance = query.value("loyalty_points_balance").toUInt();
            const float creditBalance = query.value("credit_balance").toFloat();

            u = new CustomerUser(id, name, username, email, homeAddress, pointsBalance, creditBalance);
        }
        else if (userType == "KitchenStaff") {
            u = new KitchenStaffUser(id, name, username);
        }
        else if (userType == "Cashier") {
            u = new CashierStaffUser(id, name, username);
        }
        else if (userType == "Manager") {
            u = new ManagerStaffUser(id, name, username);
        }
        else if (userType == "SysAdmin") {
            u = new SysAdminStaffUser(id, name, username);
        }
        else {
            qWarning() << "Unknown user_type:" << userType;
            continue;
        }

        if (u != nullptr) {
            UserDatabase::users.append(u);
        }
    }

    return true;
}

bool RealDatabase::loadIngredients() {
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        return false;
    }
    IngredientDatabase::cleanup();

    QSqlQuery query(db);
    if (!query.exec("SELECT name, quantity FROM ingredients ORDER BY name ASC;")) {
        qWarning() << "loadIngredients failed:" << query.lastError().text();
        return false;
    }

    while (query.next()) {
        const QString name = query.value("name").toString();
        const uint qty = query.value("quantity").toUInt();
        IngredientDatabase::ingredients.insert(name, qty);
    }
    return true;
}

bool RealDatabase::loadMenuItems() {
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        return false;
    }

    MenuDatabase::cleanup();
    QMap<int, QMap<QString, uint>> recipes;
    QSqlQuery ingQuery(db);
    if (!ingQuery.exec("SELECT menu_items_id, ingredient_name, quantity FROM menu_items_ingredients;")) {
        qWarning() << "loadMenuItems (ingredients) failed:" << ingQuery.lastError().text();
        return false;
    }

    while (ingQuery.next()) {
        recipes[ingQuery.value("menu_items_id").toInt()]
               [ingQuery.value("ingredient_name").toString()] = ingQuery.value("quantity").toUInt();
    }

    QSqlQuery menuQuery(db);
    if (!menuQuery.exec("SELECT id, name, category, price FROM menu_items ORDER BY id ASC;")) {
        qWarning() << "loadMenuItems failed:" << menuQuery.lastError().text();
        return false;
    }

    while (menuQuery.next()) {
        const int id = menuQuery.value("id").toInt();
        const QString name = menuQuery.value("name").toString();
        const QString categoryStr = menuQuery.value("category").toString();
        const float price = menuQuery.value("price").toFloat();

        MenuCategory category;
        if (categoryStr == "Sandwich") {
            category = MenuCategory::Sandwich;
        }
        else if (categoryStr == "HotBeverage"){
            category = MenuCategory::HotBeverage;
        }
        else if (categoryStr == "ColdBeverage"){
            category = MenuCategory::ColdBeverage;
        }
        else {
            qWarning() << "Unkown menu_items category:" << categoryStr;
            continue;
        }

        MenuItem* item = new MenuItem(name, category, price, recipes.value(id));
        MenuDatabase::menu_items.append(item);
    }
    return true;
}

bool RealDatabase::loadOrders() {
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        return false;
    }
    OrderQueue::cleanup();

    QMap<uint, CustomerUser*> customersById;
    {
        QSqlQuery userQuery(db);
        if (!userQuery.exec("SELECT id, user_type FROM users ORDER BY id ASC;")) {
            qWarning() << "loadOrders (users lookup) failed:" << userQuery.lastError().text();
            return false;
        }
        int idx = 0;
        while (userQuery.next()) {
            const uint dbId = userQuery.value("id").toUInt();
            const QString uType = userQuery.value("user_type").toString();
            if (idx < UserDatabase::users.size() && uType == "Customer") {
                customersById[dbId] = dynamic_cast<CustomerUser*>(UserDatabase::users[idx]);
            }
            ++idx;
        }
    }

    QMap<int, MenuItem*> menuItemsById;
    {
        QSqlQuery mQuery(db);
        if (!mQuery.exec("SELECT id FROM menu_items ORDER BY id ASC;")) {
            qWarning() << "loadOrders (menu lookup) failed:" << mQuery.lastError().text();
            return false;
        }
        int idx = 0;
        while (mQuery.next()) {
            const int dbMenuId = mQuery.value("id").toInt();
            if (idx < MenuDatabase::menu_items.size()) {
                menuItemsById[dbMenuId] = MenuDatabase::menu_items[idx];
            }
            ++idx;
        }
    }

    QMap<uint, QList<MenuItem*>> itemsByOrderId;
    QSqlQuery itemsQuery(db);
    if (!itemsQuery.exec("SELECT order_id, menu_items_id FROM order_items ORDER BY id ASC;")) {
        qWarning() << "loadOrders (order_items) failed:" << itemsQuery.lastError().text();
        return false;
    }

    while (itemsQuery.next()) {
        const uint orderId = itemsQuery.value("order_id").toUInt();
        const int menuItemId = itemsQuery.value("menu_items_id").toInt();
        MenuItem* mi = menuItemsById.value(menuItemId, nullptr);
        if (mi != nullptr) {
            itemsByOrderId[orderId].append(mi);
        }
    }

    QSqlQuery orderQuery(db);
    if (!orderQuery.exec("SELECT order_id, customer_id, order_type, status, loyalty_points_used, credit_used "
                         "FROM orders ORDER BY order_id ASC;")) {
        qWarning() << "loadOrders failed:" << orderQuery.lastError().text();
        return false;
    }


    while (orderQuery.next()) {
        const uint orderId = orderQuery.value("order_id").toUInt();
        const uint customerId = orderQuery.value("customer_id").toUInt();
        const QString orderTypeStr = orderQuery.value("order_type").toString();
        const QString statusStr = orderQuery.value("status").toString();
        const uint pointsUsed = orderQuery.value("loyalty_points_used").toUInt();
        const float creditUsed = orderQuery.value("credit_used").toFloat();

        CustomerUser* customer = customersById.value(customerId, nullptr);
        if (customer == nullptr) {
            qWarning() << "Order" << orderId << "references missing customer_id" << customerId;
            continue;
        }

        OrderType orderType = (orderTypeStr == "InPerson") ? OrderType::InPerson : OrderType::Online;
        OrderStatus status = OrderStatus::InProgress;
        if (statusStr == "InProgress") {
            status = OrderStatus::InProgress;
        }
        else if (statusStr == "Completed") {
            status = OrderStatus::Completed;
        }
        else if (statusStr == "PickedUp") {
            status = OrderStatus::PickedUp;
        }
        else if (statusStr == "Cancelled") {
            status = OrderStatus::Cancelled;
        }

        Order* order = new Order(orderId, customer, itemsByOrderId.value(orderId), orderType, pointsUsed, creditUsed);
        order->status = status;

        if (status == OrderStatus::InProgress) {
            OrderQueue::order_queue.append(order);
        }
        else {
            OrderQueue::order_history.append(order);
        }
    }

    return true;
}

bool RealDatabase::storeOrder(Order* order) {
    // TODO: put new order in database
}

bool RealDatabase::updateOrderStatus(uint order_id, OrderStatus status) {
    QSqlDatabase db = database();
    QSqlQuery query(db);
    QString qtext = QString("UPDATE orders SET status = %1 WHERE id = %2;")
            .arg(orderstatus_to_str(status))
            .arg(order_id);
    bool rc = query.exec(qtext);
    if (!rc) {
        qWarning() << "Error updating order status" << query.lastError();
    }
    return rc;
}

bool RealDatabase::updateCustomerCreditBalance(CustomerUser* customer, float amount) {
    QSqlDatabase db = database();
    QSqlQuery query(db);
    QString qtext = QString("UPDATE users SET credit_balance = credit_balance + %1 WHERE id = %2;")
            .arg(amount)
            .arg(customer->id);
    bool rc = query.exec(qtext);
    if (!rc) {
        qWarning() << "Error updating credit balance: " << query.lastError();
    }
    return rc;
}

bool RealDatabase::updateCustomerPointBalance(CustomerUser* customer, uint amount) {
    QSqlDatabase db = database();
    QSqlQuery query(db);
    QString qtext = QString("UPDATE users SET loyalty_points_balance = loyalty_points_balance + %1 WHERE id = %2;")
            .arg(amount)
            .arg(customer->id);
    bool rc = query.exec(qtext);
    if (!rc) {
        qWarning() << "Error updating loyalty point balance: " << query.lastError();
    }
    return rc;
}
