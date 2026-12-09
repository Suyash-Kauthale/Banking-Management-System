#include "Customer.h"

using namespace std;

int Customer::nextId = 1;

Customer::Customer(string name, string phone) {
    id = nextId++;
    this->name = name;
    this->phone = phone;
}

Customer::Customer(int id, string name, string phone) {
    this->id = id;
    this->name = name;
    this->phone = phone;
    if (id >= nextId) nextId = id + 1;   // never give a new customer a loaded id
}

// [Unit 3: Copy constructor] Called whenever a Customer is copied, for example by push_back into a vector.
Customer::Customer(const Customer& other) {
    id = other.id;
    name = other.name;
    phone = other.phone;
    accountNumbers = other.accountNumbers;
}

void Customer::removeAccount(int accountNumber) {
    for (int i = 0; i < (int)accountNumbers.size(); i++) {
        if (accountNumbers[i] == accountNumber) {
            accountNumbers.erase(accountNumbers.begin() + i);
            return;
        }
    }
}
