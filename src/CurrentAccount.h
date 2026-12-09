#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "Account.h"

// [Unit 4: Single inheritance] CurrentAccount IS-A Account. No interest, but the balance may go down to -OVERDRAFT_LIMIT.
class CurrentAccount : public Account {
public:
    static const double OVERDRAFT_LIMIT;
    static const double INTEREST_RATE;

    CurrentAccount(int customerId, double openingBalance);
    CurrentAccount(int accountNumber, int customerId, double balance);

    double maxWithdrawal() const { return balance + OVERDRAFT_LIMIT; }   // [Unit 4: Method overriding]
    double interestRate() const { return INTEREST_RATE; }
    std::string type() const { return "Current"; }
};

#endif
