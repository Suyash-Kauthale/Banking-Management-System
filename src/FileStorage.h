#ifndef FILESTORAGE_H
#define FILESTORAGE_H

#include "Storage.h"

// Saves data in a folder:
//   customers.txt, accounts.txt, users.txt  - text (CSV) files
//   transactions.dat                        - binary file, fixed-size records
//   audit.log                               - text file, only appended to
class FileStorage : public Storage {   // [Unit 4: Inheritance] implements the abstract Storage
private:
    std::string folder;

    std::string path(std::string fileName) const { return folder + "/" + fileName; }
    bool saveFile(std::string fileName, std::string text);
    std::vector<std::string> splitLine(std::string line) const;

    void loadCustomers(std::vector<Customer>& customers);
    void loadAccounts(std::vector<Account*>& accounts);
    void loadUsers(std::vector<User*>& users);
    void loadTransactions(std::vector<Transaction>& transactions);

public:
    FileStorage(std::string folder);

    bool loadAll(std::vector<Customer>& customers, std::vector<Account*>& accounts,
                 std::vector<Transaction>& transactions, std::vector<User*>& users);
    bool saveAll(const std::vector<Customer>& customers, const std::vector<Account*>& accounts,
                 const std::vector<User*>& users);
    bool writeTransaction(const Transaction& t);
    bool readTransaction(int index, Transaction& t);
    void writeLog(std::string line);
};

#endif
