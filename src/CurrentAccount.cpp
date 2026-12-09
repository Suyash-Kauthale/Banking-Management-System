#include "CurrentAccount.h"

const double CurrentAccount::OVERDRAFT_LIMIT = 10000.0;
const double CurrentAccount::INTEREST_RATE = 0.0;

CurrentAccount::CurrentAccount(int customerId, double openingBalance)
    : Account(customerId, openingBalance) {   // [Unit 4: Base-class constructor call]
}

CurrentAccount::CurrentAccount(int accountNumber, int customerId, double balance)
    : Account(accountNumber, customerId, balance) {
}
