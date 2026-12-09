#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include "Date.h"

// [Unit 5: Binary file record] One deposit, withdrawal, transfer, ... The type is a char array, NOT a
// string: a string only holds a pointer to its text, so writing it to a binary
// file would save the pointer. With only ints, doubles and chars the whole
// object can be written and read back with write() and read().
class Transaction {
private:
    int id;              // = record number in transactions.dat
    int accountNumber;
    int otherAccount;    // other side of a transfer, 0 otherwise
    char type[16];       // "DEPOSIT", "WITHDRAW", "TRANSFER_IN", ...
    double amount;
    double balanceAfter;
    Date date;

public:
    Transaction();       // [Unit 3: Default constructor] needed for new Transaction[n] and for reading the file
    Transaction(int id, int accountNumber, const char* type, double amount,
                double balanceAfter, int otherAccount, const Date& date);

    int getId() const { return id; }
    int getAccountNumber() const { return accountNumber; }
    const char* getType() const { return type; }
    Date getDate() const { return date; }

    friend std::ostream& operator<<(std::ostream& out, const Transaction& t);   // [Unit 2: Friend] [Unit 3: Operator overloading]
};

#endif
