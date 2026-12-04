#include "order.h"
#include "orderqueue.h"

void OrderQueue::new_order(Order* order) {
    order_queue.append(order);
}

Order* OrderQueue::pop_first_order() {
    if (order_queue.empty()) {
        return nullptr;
    }
    Order* ret = order_queue.takeFirst();
    ret->status = OrderStatus::Completed;
    order_history.push_back(ret);
    return ret;
}

QList<Order*> OrderQueue::get_orders() {
    return order_queue;
}

QList<Order*> OrderQueue::get_order_history() {
    return order_history;
}

Order* OrderQueue::get_current_order_for_customer(CustomerUser* customer) {
    // get first order with matching customer
    for (Order *order : get_orders()) {
        if (*order->customer == *customer) {
            return order;
        }
    }
    // completed but not picked up yet
    for (Order *order : get_order_history_for_customer(customer)) {
        if (order->status == OrderStatus::Completed) {
            return order;
        }
    }
    return nullptr;
}

QList<Order*> OrderQueue::get_ready_for_pickup_orders(){
    QList<Order*> ready;
    for (Order* order : order_queue) {
        if (order!= nullptr && order->status == OrderStatus::Completed) {
            ready.append(order);
        }
    }
    for (Order* order : order_history) {
        if (order != nullptr && order->status == OrderStatus::Completed) {
            ready.append(order);
        }
    }
    return ready;
}


QList<Order*> OrderQueue::get_order_history_for_customer(CustomerUser* customer) {
    QList<Order*> out = QList<Order*>();
    int max = 5; // show only 5
    QList<Order*> orders = get_order_history();
    QList<Order*>::const_iterator i = orders.constEnd();
    while (i != orders.constBegin() && max) {
        --i; // decrement first because constend is off the end
        Order* order = *i;
        if (*order->customer == *customer) {
            out.push_back(order);
            max--;
        }
    }
    return out;
}

void OrderQueue::cancel_order(Order* target_order) {
    if (target_order == nullptr) {
        return;
    }
    target_order->status = OrderStatus::Cancelled;
    int index = order_queue.indexOf(target_order);
    if (index != -1) {
        Order* order = order_queue.takeAt(index);
        order_history.append(order);
     }
}

void OrderQueue::cleanup() {
    qDeleteAll(order_queue);
    qDeleteAll(order_history);
    order_queue.clear();
    order_history.clear();
}
