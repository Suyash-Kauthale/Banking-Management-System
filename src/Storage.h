#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <vector>
#include "Account.h"
#include "Customer.h"
#include "Transaction.h"
#include "User.h"

// [Unit 1: Abstraction] [Unit 4: Abstract class] [Unit 6: Dependency Inversion (SOLID)]
// Abstract class: says WHAT a storage must do, not HOW. Bank only uses a
// Storage*, so FileStorage could be swapped (e.g. for SQLite) without changing Bank.
class Storage {
public:
    virtual ~Storage() {}   // [Unit 4: Virtual destructor]

    // Objects made with new while loading are owned (and deleted) by the caller.
    virtual bool loadAll(std::vector<Customer>& customers, std::vector<Account*>& accounts,
                         std::vector<Transaction>& transactions, std::vector<User*>& users) = 0;
    virtual bool saveAll(const std::vector<Customer>& customers,
                         const std::vector<Account*>& accounts,
                         const std::vector<User*>& users) = 0;
    virtual bool writeTransaction(const Transaction& t) = 0;
    virtual bool readTransaction(int index, Transaction& t) = 0;
    virtual void writeLog(std::string line) = 0;
};

#endif
