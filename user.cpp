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

User* UserDatabaseInterface::find_user(const uint loyalty_points_id) {
    for (User *u : UserDatabase::users) {
        CustomerUser* user = dynamic_cast<CustomerUser*>(u);
        if (user == nullptr) { continue; }
        else {
            if (user->loyalty_points_id == loyalty_points_id) {
                return u;
            }
        }
    }
    return nullptr;
}

QList<User*> UserDatabaseInterface::get_users() {
    return UserDatabase::users;
}


void CustomerUser::edit_loyalty_points(int amount) {
    // TODO: fix to work with SQL
    loyalty_points_balance += amount;
}

void CustomerUser::edit_credit(float amount) {
    // TODO: fix to work with SQL
    credit_balance += amount;
}
