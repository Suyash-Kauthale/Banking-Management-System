#include "FixedDepositAccount.h"

const double FixedDepositAccount::INTEREST_RATE = 6.5;
const double FixedDepositAccount::PENALTY_RATE = 1.0;

FixedDepositAccount::FixedDepositAccount(int customerId, double openingBalance)
    : Account(customerId, openingBalance) {
    startDate = Date::today();
}

FixedDepositAccount::FixedDepositAccount(int accountNumber, int customerId, double balance,
                                         const Date& startDate)
    : Account(accountNumber, customerId, balance) {
    this->startDate = startDate;
}

// Start date + 12 months, same day. Months are counted from January = 0.
Date FixedDepositAccount::maturityDate() const {
    int months = startDate.getMonth() - 1 + LOCK_IN_MONTHS;
    return Date(startDate.getDay(), months % 12 + 1, startDate.getYear() + months / 12);
}

double FixedDepositAccount::penaltyFor(double amount) const {
    if (isLocked()) return amount * PENALTY_RATE / 100;
    return 0;
}

// While locked, amount + 1% penalty must fit in the balance: at most balance / 1.01.
double FixedDepositAccount::maxWithdrawal() const {
    if (isLocked()) return balance / (1 + PENALTY_RATE / 100);
    return balance;
}

// [Unit 4: Method overriding] Overrides Account::withdraw(): the penalty is taken out together with the amount.
bool FixedDepositAccount::withdraw(double amount) {
    if (!canWithdraw(amount)) return false;
    balance -= amount + penaltyFor(amount);
    if (balance < 0) balance = 0;   // the 0.005 tolerance could leave a tiny minus
    return true;
}
