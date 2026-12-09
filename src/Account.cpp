#include "Account.h"
#include <iomanip>

using namespace std;

// [Unit 2: Static data members] Static members are shared by all objects, so they are defined once, here.
int Account::totalAccounts = 0;
int Account::nextAccountNumber = 1001;

Account::Account(int customerId, double openingBalance) {
    accountNumber = nextAccountNumber++;
    this->customerId = customerId;   // [Unit 2: this pointer]
    balance = openingBalance;
    totalAccounts++;
}

Account::Account(int accountNumber, int customerId, double balance) {
    this->accountNumber = accountNumber;
    this->customerId = customerId;
    this->balance = balance;
    reserveAccountNumber(accountNumber);
    totalAccounts++;
}

bool Account::deposit(double amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

// [Unit 4: Run-time polymorphism] Same rule for every type; only the virtual maxWithdrawal() differs.
// The 0.005 allows for tiny double rounding errors (like 0.1 + 0.2).
bool Account::canWithdraw(double amount) const {
    return amount > 0 && amount <= maxWithdrawal() + 0.005;
}

bool Account::withdraw(double amount) {
    if (!canWithdraw(amount)) return false;
    balance -= amount;
    return true;
}

// A new account never gets a number that was used before (even by a closed account).
void Account::reserveAccountNumber(int usedNumber) {
    if (usedNumber >= nextAccountNumber) nextAccountNumber = usedNumber + 1;
}

// [Unit 2: Friend function] [Unit 3: Operator overloading <<] Not a member, but may read protected data.
ostream& operator<<(ostream& out, const Account& a) {
    out << left << setw(10) << a.accountNumber << setw(14) << a.type() << setw(10) << a.customerId
        << right << fixed << setprecision(2) << setw(14) << a.balance
        << setw(8) << a.interestRate() << "%";
    return out;
}
