#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>
#include <string>

// [Unit 4: Abstract class] Abstract base class: it has pure virtual functions (= 0), so only derived
// objects (SavingsAccount, CurrentAccount, ...) can be created.
// Functions written inside the class are automatically inline.
class Account {
protected:   // [Unit 1: Encapsulation] data is hidden; only member functions change it
    int accountNumber;
    int customerId;
    double balance;
    static int totalAccounts;       // [Unit 2: Static data member] live count: ++ in constructor, -- in destructor
    static int nextAccountNumber;   // only ever goes up

public:
    Account(int customerId, double openingBalance);               // [Unit 3: Constructor overloading] new account
    Account(int accountNumber, int customerId, double balance);   // loaded from file
    virtual ~Account() { totalAccounts--; }   // [Unit 3: Destructor] [Unit 4: Virtual destructor] delete through Account* is safe

    bool deposit(double amount);
    bool canWithdraw(double amount) const;
    virtual bool withdraw(double amount);

    // [Unit 4: Pure virtual functions, method overriding] Every account type answers these differently.
    virtual double maxWithdrawal() const = 0;
    virtual double interestRate() const = 0;
    virtual std::string type() const = 0;

    int getAccountNumber() const { return accountNumber; }   // [Unit 2: Inline const member functions]
    int getCustomerId() const { return customerId; }
    double getBalance() const { return balance; }
    static int getTotalAccounts() { return totalAccounts; }   // [Unit 2: Static member function]
    static void reserveAccountNumber(int usedNumber);

    friend std::ostream& operator<<(std::ostream& out, const Account& a);   // [Unit 2: Friend] [Unit 3: Operator overloading]
};

#endif
