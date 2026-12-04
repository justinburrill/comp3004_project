#include "user.h"
#include "realdatabase.h"

User* UserDatabaseInterface::find_user(const QStringView name) {
    for (User *u : UserDatabase::users) {
        if (u->name == name || u->username == name) {
            return u;
        }
    }
    return nullptr;
}

User* UserDatabaseInterface::find_user(const uint id) {
    for (User *u : UserDatabase::users) {
        if (u->id == id) {
            return u;
        }
    }
    return nullptr;
}

QList<User*> UserDatabaseInterface::get_users() {
    return UserDatabase::users;
}


void CustomerUser::edit_loyalty_points(int amount) {
    loyalty_points_balance += amount;
    (void) RealDatabase::updateCustomerPointBalance(this, amount);
}

void CustomerUser::edit_credit(float amount) {
    credit_balance += amount;
    (void) RealDatabase::updateCustomerCreditBalance(this, amount);
}
