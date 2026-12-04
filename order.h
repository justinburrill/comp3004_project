#ifndef ORDER_H
#define ORDER_H



#include "math.h"
#include "menuitem.h"
#include "user.h"

class MainWindow;

#include <QString>

const float TAX_RATE = 1.15;

enum class OrderType {Online, InPerson};

enum class OrderStatus {InProgress, Completed, PickedUp, Cancelled};

QString ordertype_to_str(OrderType type);

QString orderstatus_to_str(OrderStatus type);

class Order {
private:
    static uint current_order_id;

public:
    friend class RealDatabase;
    uint order_id;
    CustomerUser* customer;
    QList<MenuItem*> menu_items;
    OrderType type;
    OrderStatus status;
    uint loyalty_points_used;
    float credit_used;

    Order(CustomerUser* customer, QList<MenuItem*> menu_items, OrderType type, uint points_used = 0, float credit_used = 0.0f)
        : order_id(current_order_id), customer(customer), menu_items(menu_items), type(type), status(OrderStatus::InProgress), loyalty_points_used(points_used), credit_used(credit_used)
    {
        current_order_id++; // increment for next order
    }

    // copy constructor
    Order(const Order& order)
        : order_id(current_order_id),
          customer(order.customer),
          menu_items(order.menu_items),
          type(order.type),
          status(order.status),
          loyalty_points_used(order.loyalty_points_used),
          credit_used(order.credit_used)
    {
        current_order_id++;
    }

    QString generate_info_text(bool include_status = true);
    QString generate_mini_summary();
    float subtotal_cost();
    // after taxes
    float total_cost();
    // total after loyalty points and credit are applied
    float remaining_cost();
    uint loyalty_points_earned_from_order();
    // reset values to default (for building order in menu)
    void reset();
    // most amount of loyalty points that can be applied to an order
    uint max_loyalty_points_to_apply();
    void view_details_in_message_box(MainWindow *window);
};


#endif // ORDER_H
