#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

// [Unit 4: Hierarchical inheritance] Admin and CustomerUser both derive from User.
// A bank employee: can see and manage every account.
class Admin : public User {
public:
    Admin(std::string username, unsigned long pinHash);

    std::string role() const { return "Admin"; }
    bool isAdmin() const { return true; }
    int getCustomerId() const { return 0; }                    // not linked to a customer
    bool canAccessAccount(const Account&) const { return true; }   // [Unit 4: Method overriding]
};

#endif
