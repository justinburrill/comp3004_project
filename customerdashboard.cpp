#include "user.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "order.h"
#include "orderqueue.h"
#include "widget_helpers.h"
#include "math.h"

#include <QMessageBox>
#include <QLabel>

void MainWindow::generate_customer_dashboard() {
    delete_children(ui->current_order_contents);
    delete_children(ui->order_history_content);
    CustomerUser *customer = static_cast<CustomerUser*>(current_user);
    QString customer_info_txt = QString("%1 (%2)\nLoyalty points balance (ID %3): %4\nCredit balance: %5\nEmail: %6\nAddress: %7")
            .arg(customer->name)
            .arg(customer->username)
            .arg(customer->id)
            .arg(customer->loyalty_points_balance)
            .arg(format_float(customer->credit_balance))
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
        ui->order_history_content->addWidget(empty_label);
    }
    else {
        for (Order *order : orders) {
            QLabel *order_label = new QLabel(order->generate_mini_summary(), this);
            QPushButton* details_button = new QPushButton();
            details_button->setText("View details");
            connect(details_button, &QPushButton::clicked, this, [order, this] {
                order->view_details_in_message_box(this);
            });
            ui->order_history_content->addWidget(order_label);
            ui->order_history_content->addWidget(details_button);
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
    QString balance_txt = QString("Points available: %1    Credit available: %2")
            .arg(temp_order.customer->loyalty_points_balance)
            .arg(format_float(temp_order.customer->credit_balance));
    ui->current_balances_label->setText(balance_txt);
    fix_balance_entries();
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
    generate_order_preview();
}

void MainWindow::on_credit_usage_entry_editingFinished() {
    generate_order_preview();
}

void MainWindow::on_cancel_order_button_clicked() {
    if (current_active_order == nullptr) {
        QMessageBox::information(this, "Cancel Order Error", "No current order to cancel.");
    }
    else {
        CustomerUser *customer = current_active_order->customer;
        float amt_paid = current_active_order->remaining_cost(); // amount left, not credit or points
        customer->edit_credit(current_active_order->credit_used + amt_paid);
        customer->edit_loyalty_points(current_active_order->loyalty_points_used);
        if (current_active_order->status == OrderStatus::InProgress) {
            // EXCLUDED: return ingredients to inventory
        }
        else if (current_active_order->status == OrderStatus::Completed) {
            // "Any loyalty points earned from the cancelled order are removed from the customer's loyalty points balance."
            customer->edit_loyalty_points(-current_active_order->loyalty_points_earned_from_order());
        }
        // the total of in-progress orders is given to the user as account credit
        // the credit/loyalty points spent on completed (not picked up) orders is refunded to the account
        // picked up orders can't be cancelled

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
    fix_balance_entries();
    // spend loyalty points
    temp_order.customer->edit_credit(-temp_order.credit_used);
    temp_order.customer->edit_loyalty_points(-temp_order.loyalty_points_used);
    OrderQueue::new_order(new Order(temp_order));
    temp_order.reset();
    temp_order.customer = static_cast<CustomerUser*>(current_user);
    ui->back_button->hide();
    switch_to_customer_dashboard();
}

// clamp values to max/min and check for errorss
void MainWindow::fix_balance_entries() {

    // credit
    {
        QString text = ui->credit_usage_entry->text();
        bool ok;
        float value = text.toFloat(&ok);
        if (text.size() == 0) {
            value = 0; // default
        }
        else if (ok) {
            value = clamp(value, 0, temp_order.customer->credit_balance);
            ui->credit_usage_entry->setText(QString("%1").arg(format_float(value)));
        }
        else {
            QMessageBox::information(this, "Payment Error", "Need to provide valid float for account credit used.");
            return;
        }
        temp_order.credit_used = value;
    }

    // loyalty
    {
        QString text = ui->point_usage_entry->text();
        uint value;
        bool ok;
        value = text.toUInt(&ok);
        if (text.size() == 0) {
            value = 0; // default
        }
        else if (ok) {
            int max_amt = min(temp_order.max_loyalty_points_to_apply(), temp_order.customer->loyalty_points_balance);
            value = clamp(value, 0, max_amt);
            ui->point_usage_entry->setText(QString("%1").arg(value));
        }
        else {
            QMessageBox::information(this, "Payment Error", "Need to provide valid uint for loyalty points used.");
            return;
        }
        temp_order.loyalty_points_used = value;
    }
}
