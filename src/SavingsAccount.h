#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "Account.h"

// [Unit 4: Single inheritance] SavingsAccount IS-A Account. Must always keep a minimum balance; earns interest.
class SavingsAccount : public Account {
public:
    static const double MIN_BALANCE;   // [Unit 2: Static constant member]
    static const double INTEREST_RATE;

    SavingsAccount(int customerId, double openingBalance);
    SavingsAccount(int accountNumber, int customerId, double balance);

    double maxWithdrawal() const { return balance - MIN_BALANCE; }   // [Unit 4: Method overriding]
    double interestRate() const { return INTEREST_RATE; }
    std::string type() const { return "Savings"; }
};

#endif
