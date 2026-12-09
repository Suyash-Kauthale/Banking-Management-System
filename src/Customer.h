#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>

// [Unit 2: Class] Stores account NUMBERS, never Account pointers, so closing an account
// can never leave a dangling pointer.
class Customer {
private:   // [Unit 1: Encapsulation]
    int id;
    std::string name;
    std::string phone;
    std::vector<int> accountNumbers;
    static int nextId;   // [Unit 2: Static data member]

public:
    Customer(std::string name, std::string phone);           // [Unit 3: Constructor overloading] new customer
    Customer(int id, std::string name, std::string phone);   // loaded from file
    Customer(const Customer& other);                         // [Unit 3: Copy constructor]

    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getPhone() const { return phone; }
    const std::vector<int>& getAccountNumbers() const { return accountNumbers; }

    void addAccount(int accountNumber) { accountNumbers.push_back(accountNumber); }
    void removeAccount(int accountNumber);
};

#endif
