#ifndef USER_H
#define USER_H
#include <QString>
#include <QList>

enum class UserType {Cashier, KitchenStaff, Manager, SysAdmin, Customer};

QString usertype_to_str(UserType type);

class User {
public:
    QString name;
    QString username;

    User(QString name, QString username)
        : name(name), username(username)
    {}

    virtual UserType get_type() const = 0;

    bool operator==(User& r) {
        return this->name == r.name && this->username == r.username;
    }
};

class CustomerUser : public User {
private:
    // TODO: should be auto incremented by the SQL database, shouldn't be handled here
    static uint current_loyalty_points_id; // auto-increment
public:
    friend class RealDatabase;
    QString email;
    QString home_address;
    uint loyalty_points_id;
    uint loyalty_points_balance;
    float credit_balance;

    CustomerUser(QString name, QString username, QString email, QString home_address, uint loyalty_points_balance = 0, float credit_balance = 0.0f)
        : User(name, username),
          email(email), home_address(home_address),
          loyalty_points_id(current_loyalty_points_id),
          loyalty_points_balance(loyalty_points_balance),
          credit_balance(credit_balance)
    {
        current_loyalty_points_id++; // increment for next customer
    }

    UserType get_type() const {
        return UserType::Customer;
    }

    void edit_loyalty_points(int amount);
    void edit_credit(float amount);
};

class StaffUser : public User {
private:
    static uint current_staff_id; // auto-increment
public:
    uint staff_id;
    friend class RealDatabase;
    StaffUser(QString name, QString username) : User(name, username), staff_id(current_staff_id) {
        // increment for next staff member
        current_staff_id++;
    }

};

class KitchenStaffUser : public StaffUser {
public:
    KitchenStaffUser(QString name, QString username) : StaffUser(name, username) {}

    UserType get_type() const {
        return UserType::KitchenStaff;
    }
};

class CashierStaffUser : public StaffUser {
public:
    CashierStaffUser(QString name, QString username) : StaffUser(name, username) {}

    UserType get_type() const {
        return UserType::Cashier;
    }
};

class ManagerStaffUser : public StaffUser {
public:
    ManagerStaffUser(QString name, QString username) : StaffUser(name, username) {}

    UserType get_type() const {
        return UserType::Manager;
    }
};

class SysAdminStaffUser : public StaffUser {
public:
    SysAdminStaffUser(QString name, QString username) : StaffUser(name, username) {}

    UserType get_type() const {
        return UserType::SysAdmin;
    }
};

class UserDatabaseInterface {
public:
    static User* find_user(const QStringView name);
    static User* find_user(const uint loyalty_points_id);
    static QList<User*> get_users();
};

#endif // USER_H
