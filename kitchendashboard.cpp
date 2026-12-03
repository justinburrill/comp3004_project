#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "order.h"
#include "orderqueue.h"
#include "widget_helpers.h"
#include <QLabel>

void MainWindow::generate_kitchen_dashboard() {
    QList<Order*> active_orders = OrderQueue::get_orders();
    delete_children(ui->kitchen_order_content);
    if (active_orders.empty()){
        QLabel *empty_label = new QLabel("No active orders in queue.", this);
        ui->kitchen_order_content->addWidget(empty_label);
    }
    else
    {
        for (Order *order : active_orders) {
            QLabel *order_label= new QLabel(order->generate_info_text(), this);
            ui->kitchen_order_content->addWidget(order_label);
        }
    }
}

void MainWindow::generate_cashier_dashboard() {
    delete_children(ui->cashier_orders_layout);

    QList<Order*> ready_orders = OrderQueue::get_ready_for_pickup_orders();
    if (ready_orders.isEmpty()) {
        ui->cashier_orders_layout->addWidget(new QLabel("No orders ready for pickup.", this));
        return;
    }

    for (Order* order : ready_orders) {
        QLabel* order_label = new QLabel(order->generate_info_text(true), this);
        ui->cashier_orders_layout->addWidget(order_label);

        QPushButton* pickup_button = new QPushButton("Mark as Picked Up", this);
        connect(pickup_button, &QPushButton::clicked, this, [this, order]() {
            order->status = OrderStatus::PickedUp;
            //TODO: database update status to pickedup
            generate_cashier_dashboard();
        });
        ui->cashier_orders_layout->addWidget(pickup_button);
    }
}
