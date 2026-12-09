#ifndef FIXEDDEPOSITACCOUNT_H
#define FIXEDDEPOSITACCOUNT_H

#include "Account.h"
#include "Date.h"

// [Unit 4: Inheritance] [Unit 6: Open-Closed Principle] Added in M6 without changing Account or Bank.
// Higher interest, but locked for 12 months; withdrawing earlier costs a penalty.
class FixedDepositAccount : public Account {
private:
    Date startDate;   // [Unit 1: Encapsulation] [Composition: a Date object inside]

public:
    static const double INTEREST_RATE;
    static const double PENALTY_RATE;   // percent of the amount withdrawn early
    static const int LOCK_IN_MONTHS = 12;

    FixedDepositAccount(int customerId, double openingBalance);   // starts today
    FixedDepositAccount(int accountNumber, int customerId, double balance, const Date& startDate);

    Date getStartDate() const { return startDate; }
    Date maturityDate() const;
    bool isLocked() const { return Date::today() < maturityDate(); }   // [Unit 3: Overloaded operator<]
    double penaltyFor(double amount) const;

    double maxWithdrawal() const;
    bool withdraw(double amount);   // [Unit 4: Overrides virtual Account::withdraw()]
    double interestRate() const { return INTEREST_RATE; }
    std::string type() const { return "FixedDeposit"; }
};

#endif
