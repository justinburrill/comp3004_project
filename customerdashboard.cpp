#include "user.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "order.h"
#include "orderqueue.h"
#include "widget_helpers.h"

#include <QMessageBox>
#include <QLabel>

void MainWindow::generate_customer_dashboard() {
    delete_children(ui->current_order_contents);
    delete_children(ui->order_history_content);
    CustomerUser *customer = static_cast<CustomerUser*>(current_user);
    QString customer_info_txt = QString("%1 (%2)\nLoyalty points balance (ID %3): %4\nCredit balance: %5\nEmail: %6\nAddress: %7")
            .arg(customer->name)
            .arg(customer->username)
            .arg(customer->loyalty_points_id)
            .arg(customer->loyalty_points_balance)
            .arg(customer->credit_balance)
            .arg(customer->email)
            .arg(customer->home_address);
    ui->customer_info->setText(customer_info_txt);

    current_active_order = OrderQueue::get_current_order_for_customer(customer);
    if (current_active_order == nullptr) {
        ui->current_order_contents->addWidget(new QLabel("No current order."));
        QPushButton* button = new QPushButton();
        button->setText("View menu");
        connect(button, &QPushButton::clicked, this, [this] {
            switch_to_menu();
        });
        ui->current_order_contents->addWidget(button);
        ui->cancel_order_button->hide();
    }
    else {
        ui->current_order_contents->addWidget(new QLabel(current_active_order->generate_info_text()));
        ui->cancel_order_button->show();
    }

    QList<Order*> orders = OrderQueue::get_order_history_for_customer(customer);

    if (orders.empty()) {
        QLabel *empty_label = new QLabel("No orders in history.", this);
        //FIX!!!!!!
        //ui->order_history_content->addWidget(empty_label);
    }
    else {
        for (Order *order : orders) {
            QLabel *order_label = new QLabel(order->generate_info_text(), this);
            //FIX!!!!!
            //ui->order_history_content->addWidget(order_label);
        }
    }
}

void MainWindow::switch_to_menu() {
    ui->stackedWidget->setCurrentIndex(6);
    ui->back_button->show();
    temp_order.reset();
    temp_order.customer = static_cast<CustomerUser*>(current_user);
    generate_menu();
}

void MainWindow::generate_cart() {
    delete_children(ui->cart_layout);
    if (temp_order.menu_items.size() == 0) {
        ui->cart_layout->addWidget(new QLabel("No items selected."));
    }
    for (MenuItem *item_in_cart : temp_order.menu_items) {
        ui->cart_layout->addWidget(new QLabel(item_in_cart->generate_menu_text()));
        QPushButton* button = new QPushButton();
        button->setText("Remove");
        connect(button, &QPushButton::clicked, this, [this, item_in_cart] {
            temp_order.menu_items.removeOne(item_in_cart);
            generate_cart();
        });
        ui->cart_layout->addWidget(button);
    }

    generate_order_preview();
}

void MainWindow::generate_order_preview() {
    ui->order_preview_contents->setText(temp_order.generate_info_text(false));
}

void MainWindow::generate_menu() {
    // remove and regenerate
    delete_children(ui->available_menu_item_layout);

    ui->available_menu_item_layout->addWidget(new QLabel("Available menu items:"));
    for (MenuItem *item_in_menu : MenuDatabaseInterface::get_menu_items()) {
        ui->available_menu_item_layout->addWidget(new QLabel(item_in_menu->generate_menu_text()));
        if (item_in_menu->is_sold_out()) {
            ui->available_menu_item_layout->addWidget(new QLabel("Currently sold out."));
        }
        else {
            QPushButton* button = new QPushButton();
            button->setText("Add to order");
            // add lambda function as the on-clicked event
            connect(button, &QPushButton::clicked, this, [this, item_in_menu] {
                temp_order.menu_items.push_back(item_in_menu);
                generate_cart();
            });
            ui->available_menu_item_layout->addWidget(button);
        }
    }

    generate_cart();
}

void MainWindow::on_point_usage_entry_editingFinished() {
    qDebug("Edited point usage");
    QString text = ui->point_usage_entry->text();
    uint value;
    if (text.size() == 0) {
        value = 0; // default
    }
    else {
        bool ok;
        value = text.toUInt(&ok);
        if (!ok) {
            QMessageBox::information(this, "Payment Error", "Need to provide valid uint for loyalty points used.");
            return;
        }
    }
    temp_order.loyalty_points_used = value;
    generate_order_preview();
}

void MainWindow::on_credit_usage_entry_editingFinished() {
    qDebug("Edited credit usage");
    QString text = ui->credit_usage_entry->text();
    float value;
    if (text.size() == 0) {
        value = 0.0f; // default
    }
    else {
        bool ok;
        value = text.toFloat(&ok);
        if (!ok) {
            QMessageBox::information(this, "Payment Error", "Need to provide valid float for account credit used.");
            return;
        }
    }
    temp_order.credit_used = value;
    generate_order_preview();
}

void MainWindow::on_cancel_order_button_clicked() {
    if (current_active_order == nullptr) {
        QMessageBox::information(this, "Cancel Order Error", "No current order to cancel.");
    }
    else {
        float credit_earned = current_active_order->total_cost();
        current_active_order->customer->edit_credit(credit_earned);
        OrderQueue::cancel_order(current_active_order);
        current_active_order = nullptr;
        generate_customer_dashboard();
        ui->cancel_order_button->hide();
    }
}

void MainWindow::on_submit_order_button_clicked() {
    if (temp_order.menu_items.size() == 0) {
        QMessageBox::information(this, "Order Error", "Empty cart, try again.");
        return;
    }
    OrderQueue::new_order(new Order(temp_order));
    temp_order.reset();
    temp_order.customer = static_cast<CustomerUser*>(current_user);
    ui->back_button->hide();
    switch_to_customer_dashboard();
}
