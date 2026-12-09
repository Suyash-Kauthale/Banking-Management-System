#include "SavingsAccount.h"

const double SavingsAccount::MIN_BALANCE = 1000.0;
const double SavingsAccount::INTEREST_RATE = 4.0;

// [Unit 4: Base-class constructor call] The base class part is built first, by calling the Account constructor.
SavingsAccount::SavingsAccount(int customerId, double openingBalance)
    : Account(customerId, openingBalance) {
}

SavingsAccount::SavingsAccount(int accountNumber, int customerId, double balance)
    : Account(accountNumber, customerId, balance) {
}
