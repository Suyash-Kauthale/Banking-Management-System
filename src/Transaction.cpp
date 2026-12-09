#include "Transaction.h"
#include <cstring>
#include <iomanip>

using namespace std;

Transaction::Transaction() {
    id = -1;
    accountNumber = 0;
    otherAccount = 0;
    type[0] = '\0';
    amount = 0;
    balanceAfter = 0;
}

Transaction::Transaction(int id, int accountNumber, const char* type, double amount,
                         double balanceAfter, int otherAccount, const Date& date) {
    this->id = id;
    this->accountNumber = accountNumber;
    this->otherAccount = otherAccount;
    strncpy(this->type, type, 15);   // copy at most 15 characters...
    this->type[15] = '\0';           // ...and always end with '\0'
    this->amount = amount;
    this->balanceAfter = balanceAfter;
    this->date = date;
}

ostream& operator<<(ostream& out, const Transaction& t) {   // [Unit 3: Overloaded operator<<]
    out << left << setw(6) << t.id << t.date << "  " << left << setw(14) << t.type
        << right << fixed << setprecision(2) << setw(12) << t.amount << setw(14) << t.balanceAfter;
    if (strcmp(t.type, "TRANSFER_OUT") == 0) out << "   to " << t.otherAccount;
    else if (t.otherAccount != 0) out << "   from " << t.otherAccount;
    return out;
}
