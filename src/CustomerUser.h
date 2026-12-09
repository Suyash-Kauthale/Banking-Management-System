#ifndef CUSTOMERUSER_H
#define CUSTOMERUSER_H

#include "User.h"

// [Unit 4: Hierarchical inheritance] A customer's login. It keeps only the customer id (no copy of name or phone).
class CustomerUser : public User {
private:
    int customerId;

public:
    CustomerUser(std::string username, unsigned long pinHash, int customerId);

    std::string role() const { return "Customer"; }
    bool isAdmin() const { return false; }
    int getCustomerId() const { return customerId; }
    bool canAccessAccount(const Account& account) const {   // [Unit 4: Method overriding] only their own accounts
        return account.getCustomerId() == customerId;
    }
};

#endif
