#include "BankException.h"
#include "Validation.h"   // toText(), moneyText()

using namespace std;

BankException::BankException(string text) {
    this->text = text;
}

// [Unit 4: Base-class constructor call] Each derived constructor first calls the base constructor with its message.
AccountNotFoundException::AccountNotFoundException(int accountNumber)
    : BankException("Account " + toText(accountNumber) + " not found.") {
    this->accountNumber = accountNumber;
}

InvalidAmountException::InvalidAmountException(string reason) : BankException(reason) {
}

InsufficientFundsException::InsufficientFundsException(double maxAllowed)
    : BankException("Declined. The most this account allows is Rs. " + moneyText(maxAllowed) + ".") {
    this->maxAllowed = maxAllowed;
}
