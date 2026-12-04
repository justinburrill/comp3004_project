#ifndef USER_H
#define USER_H
#include <QString>
#include <QList>

enum class UserType {Cashier, KitchenStaff, Manager, SysAdmin, Customer};

QString usertype_to_str(UserType type);

class User {
public:
    uint id;
    QString name;
    QString username;

    User(uint id, QString name, QString username)
        : id(id), name(name), username(username)
    {}

    virtual UserType get_type() const = 0;

    bool operator==(User& r) {
        return this->name == r.name && this->username == r.username;
    }
};

class CustomerUser : public User {
public:
    friend class RealDatabase;
    QString email;
    QString home_address;
    uint loyalty_points_balance;
    float credit_balance;

    CustomerUser(uint id, QString name, QString username, QString email, QString home_address, uint loyalty_points_balance = 0, float credit_balance = 0.0f)
        : User(id, name, username),
          email(email), home_address(home_address),
          loyalty_points_balance(loyalty_points_balance),
          credit_balance(credit_balance)
    {
    }

    UserType get_type() const {
        return UserType::Customer;
    }

    void edit_loyalty_points(int amount);
    void edit_credit(float amount);
};

class StaffUser : public User {
private:
public:
    friend class RealDatabase;
    StaffUser(uint id, QString name, QString username) : User(id, name, username) {}

};

class KitchenStaffUser : public StaffUser {
public:
    KitchenStaffUser(uint id, QString name, QString username) : StaffUser(id, name, username) {}

    UserType get_type() const {
        return UserType::KitchenStaff;
    }
};

class CashierStaffUser : public StaffUser {
public:
    CashierStaffUser(uint id, QString name, QString username) : StaffUser(id, name, username) {}

    UserType get_type() const {
        return UserType::Cashier;
    }
};

class ManagerStaffUser : public StaffUser {
public:
    ManagerStaffUser(uint id, QString name, QString username) : StaffUser(id, name, username) {}

    UserType get_type() const {
        return UserType::Manager;
    }
};

class SysAdminStaffUser : public StaffUser {
public:
    SysAdminStaffUser(uint id, QString name, QString username) : StaffUser(id, name, username) {}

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
