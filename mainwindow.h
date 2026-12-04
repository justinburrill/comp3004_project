#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "user.h"
#include "menuitem.h"
#include "order.h"

// forward declaration
class Order;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_enter_button_clicked();
    void on_exit_button_clicked();
    void on_complete_order_button_clicked();
    void on_submit_order_button_clicked();
    void on_back_button_clicked();
    void on_cancel_order_button_clicked();
    void on_point_usage_entry_editingFinished();
    void on_credit_usage_entry_editingFinished();

private:
    Ui::MainWindow *ui;
    // The user who is signed in
    User* current_user = nullptr;
    // The current user's active submitted order
    Order* current_active_order = nullptr;
    // The order being constructed in the cart
    Order temp_order;

    void switch_to_dashboard(UserType type);
    void reset();
    void switch_to_customer_dashboard();
    void switch_to_kitchen_dashboard();
    void switch_to_menu();
    void switch_to_cashier_dashboard();

    void generate_customer_dashboard();
    void generate_cashier_dashboard();
    void generate_kitchen_dashboard();
    void generate_menu();
    void generate_cart();
    void generate_order_preview();
    void fix_balance_entries();
};
#endif // MAINWINDOW_H
