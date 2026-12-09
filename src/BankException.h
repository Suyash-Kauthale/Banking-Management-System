#ifndef BANKEXCEPTION_H
#define BANKEXCEPTION_H

#include <string>

// [Unit 6: Exception handling] [Unit 4: Inheritance - exception class hierarchy]
// Exceptions Bank throws when an operation is not allowed. Because they form an
// inheritance hierarchy, the UI can catch one specific class or all of them
// (BankException). The four classes are tiny, so they share one file.

class BankException {
protected:
    std::string text;
public:
    BankException(std::string text);
    virtual ~BankException() {}
    virtual std::string message() const { return text; }   // [Unit 4: Virtual function]
};

class AccountNotFoundException : public BankException {
private:
    int accountNumber;
public:
    AccountNotFoundException(int accountNumber);
    int getAccountNumber() const { return accountNumber; }
};

class InvalidAmountException : public BankException {
public:
    InvalidAmountException(std::string reason);
};

class InsufficientFundsException : public BankException {
private:
    double maxAllowed;
public:
    InsufficientFundsException(double maxAllowed);
    double getMaxAllowed() const { return maxAllowed; }
};

#endif
