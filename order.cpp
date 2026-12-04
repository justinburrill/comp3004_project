#include "math.h"
#include "menuitem.h"
#include "order.h"
#include "user.h"
#include "mainwindow.h"
#include "realdatabase.h"

#include <QMainWindow>
#include <QString>
#include <QMessageBox>

QString ordertype_to_str(OrderType type) {
    static const QString type_names[] = {
        "Online",
        "In Person"
    };
    return type_names[static_cast<int>(type)];
}

QString orderstatus_to_str(OrderStatus type) {
    static const QString status_names[] = {
        "In Progress",
        "Completed",
        "Picked Up",
        "Cancelled"
    };
    int i = static_cast<int>(type);
    return status_names[i];
}

QString Order::generate_info_text(bool include_status) {
    QString out;
    QString name = customer ==  nullptr ? "NO USER" : customer->name;
    if (include_status) {
        out = QString("%5 Order by %1 (ID %2) %3 items: %4")
            .arg(name)
            .arg(id)
            .arg(menu_items.size())
            .arg(orderstatus_to_str(status))
            .arg(ordertype_to_str(type));
    }
    else {
        out = QString("%4 Order by %1 (ID %2) %3 items")
            .arg(name)
            .arg(id)
            .arg(menu_items.size())
            .arg(ordertype_to_str(type));
    }
    for (MenuItem* item : menu_items) {
        out += QString("\n  %1 (%2)").arg(item->name).arg(item->price);
    }
    out += QString("\nSubtotal: %1\nTotal: %2\nLoyalty points redeemed: %3\nAccount credit used: %4")
            .arg(format_float(subtotal_cost()))
            .arg(format_float(total_cost()))
            .arg(loyalty_points_used)
            .arg(format_float(credit_used));
    return out;
}

QString Order::generate_mini_summary() {
    QString out = QString("(ID %2) %5 Order by %1. %3 items for %6: %4")
        .arg(customer->name)
        .arg(id)
        .arg(menu_items.size())
        .arg(orderstatus_to_str(status))
        .arg(ordertype_to_str(type))
        .arg(format_float(total_cost()));
    return out;
}

float Order::total_cost() {
    return subtotal_cost() * TAX_RATE;
}

float Order::subtotal_cost() {
    float total = 0.0f;
    for (MenuItem* item : menu_items) {
        total += item->price;
    }
    return total;
}

float Order::remaining_cost() {
    float total = total_cost();
    total -= loyalty_points_used; // 1 point = $1
    total -= credit_used;
    return total;
}

uint Order::loyalty_points_earned_from_order() {
    if (loyalty_points_used > 0) {
        return 0; // as per business rules
    }
    uint points_earned = total_cost() / 3;
    return points_earned;
}

void Order::reset() {
    customer = nullptr;
    loyalty_points_used = 0;
    credit_used = 0;
    status = OrderStatus::InProgress;
    menu_items.clear();
}

uint Order::max_loyalty_points_to_apply() {
    return 0.5 * subtotal_cost();
}

void Order::view_details_in_message_box(MainWindow *window) {
    QString text = generate_info_text();
    QMessageBox::information(window, "Order Details", text);
}

void Order::update_status(OrderStatus new_status) {
    status = new_status;
    RealDatabase::updateOrderStatus(id, status);
}
