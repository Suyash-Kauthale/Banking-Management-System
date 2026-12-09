#include "FileStorage.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include "FixedDepositAccount.h"
#include "Admin.h"
#include "CustomerUser.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdio>    // remove(), rename()
#include <cstdlib>   // atoi(), atof(), strtoul()
#include <direct.h>  // _mkdir() - Windows only

using namespace std;

FileStorage::FileStorage(string folder) {
    this->folder = folder;
    _mkdir(folder.c_str());   // if the folder already exists, nothing happens
}

// [Unit 5: ofstream, text file] Write a temporary file first and only then replace the real one, so a crash
// while writing cannot destroy the old data. On Windows rename() fails if the
// target exists, so the old file is removed first.
bool FileStorage::saveFile(string fileName, string text) {
    string temp = path(fileName + ".tmp");
    ofstream out(temp.c_str());
    if (!out) return false;
    out << text;
    out.close();
    remove(path(fileName).c_str());
    return rename(temp.c_str(), path(fileName).c_str()) == 0;
}

// "1,Asha,9876543210" -> {"1", "Asha", "9876543210"}
vector<string> FileStorage::splitLine(string line) const {
    vector<string> parts;
    stringstream ss(line);
    string part;
    while (getline(ss, part, ',')) {
        parts.push_back(part);
    }
    return parts;
}

// ---------------------------------------------------------------- loading

// On the first run the files do not exist yet: we simply start empty.
bool FileStorage::loadAll(vector<Customer>& customers, vector<Account*>& accounts,
                          vector<Transaction>& transactions, vector<User*>& users) {
    loadCustomers(customers);
    loadAccounts(accounts);
    loadUsers(users);
    loadTransactions(transactions);
    return true;
}

// [Unit 5: ifstream, reading a text file] customers.txt line: id,name,phone   (damaged lines are skipped)
void FileStorage::loadCustomers(vector<Customer>& customers) {
    ifstream in(path("customers.txt").c_str());
    string line;
    while (getline(in, line)) {
        vector<string> p = splitLine(line);
        if (p.size() == 3 && atoi(p[0].c_str()) > 0 && p[1] != "") {
            customers.push_back(Customer(atoi(p[0].c_str()), p[1], p[2]));
        }
    }
}

// accounts.txt line: type,number,customerId,balance  (+ day,month,year for a fixed deposit)
// The type decides which class is created. [Unit 2: new] [Unit 4: Account* points to a derived object]
void FileStorage::loadAccounts(vector<Account*>& accounts) {
    ifstream in(path("accounts.txt").c_str());
    string line;
    while (getline(in, line)) {
        vector<string> p = splitLine(line);
        if (p.size() != 4 && p.size() != 7) continue;
        int number = atoi(p[1].c_str());
        int customerId = atoi(p[2].c_str());
        double balance = atof(p[3].c_str());
        if (number <= 0 || customerId <= 0) continue;

        if (p[0] == "Savings") {
            accounts.push_back(new SavingsAccount(number, customerId, balance));
        } else if (p[0] == "Current") {
            accounts.push_back(new CurrentAccount(number, customerId, balance));
        } else if (p[0] == "FixedDeposit" && p.size() == 7) {
            Date start(atoi(p[4].c_str()), atoi(p[5].c_str()), atoi(p[6].c_str()));
            accounts.push_back(new FixedDepositAccount(number, customerId, balance, start));
        }
    }
}

// users.txt line: role,username,pinHash,customerId
void FileStorage::loadUsers(vector<User*>& users) {
    ifstream in(path("users.txt").c_str());
    string line;
    while (getline(in, line)) {
        vector<string> p = splitLine(line);
        if (p.size() != 4 || p[1] == "") continue;
        unsigned long pinHash = strtoul(p[2].c_str(), NULL, 10);
        if (p[0] == "Admin") {
            users.push_back(new Admin(p[1], pinHash));
        } else if (p[0] == "Customer" && atoi(p[3].c_str()) > 0) {
            users.push_back(new CustomerUser(p[1], pinHash, atoi(p[3].c_str())));
        }
    }
}

// [Unit 5: ios::binary + read()] transactions.dat: fixed-size binary records, read one after another.
void FileStorage::loadTransactions(vector<Transaction>& transactions) {
    ifstream in(path("transactions.dat").c_str(), ios::binary);
    Transaction t;
    while (in.read((char*)&t, sizeof(Transaction))) {
        transactions.push_back(t);
    }
}

// ----------------------------------------------------------------- saving

bool FileStorage::saveAll(const vector<Customer>& customers, const vector<Account*>& accounts,
                          const vector<User*>& users) {
    ostringstream c, a, u;   // build each file's text first

    for (int i = 0; i < (int)customers.size(); i++) {
        c << customers[i].getId() << "," << customers[i].getName() << ","
          << customers[i].getPhone() << "\n";
    }

    a << fixed << setprecision(2);
    for (int i = 0; i < (int)accounts.size(); i++) {
        a << accounts[i]->type() << "," << accounts[i]->getAccountNumber() << ","
          << accounts[i]->getCustomerId() << "," << accounts[i]->getBalance();
        // Only a fixed deposit has a start date. The type check makes the cast safe. [Unit 4: Downcast]
        if (accounts[i]->type() == "FixedDeposit") {
            Date d = ((FixedDepositAccount*)accounts[i])->getStartDate();
            a << "," << d.getDay() << "," << d.getMonth() << "," << d.getYear();
        }
        a << "\n";
    }

    for (int i = 0; i < (int)users.size(); i++) {
        u << users[i]->role() << "," << users[i]->getUsername() << ","
          << users[i]->getPinHash() << "," << users[i]->getCustomerId() << "\n";
    }

    return saveFile("customers.txt", c.str()) && saveFile("accounts.txt", a.str()) &&
           saveFile("users.txt", u.str());
}

// ---------------------------------------------------- binary transactions

// [Unit 5: File pointer seekp(), modes ios::app and ios::in | ios::out, write()]
// Every record has the same size, so record N starts at byte N * sizeof(Transaction).
bool FileStorage::writeTransaction(const Transaction& t) {
    string fileName = path("transactions.dat");
    ofstream create(fileName.c_str(), ios::binary | ios::app);   // creates the file if missing
    create.close();
    // ios::in | ios::out opens the file for updating without erasing it.
    fstream file(fileName.c_str(), ios::in | ios::out | ios::binary);
    if (!file) return false;
    file.seekp((long)t.getId() * sizeof(Transaction), ios::beg);   // move the "put" pointer
    file.write((const char*)&t, sizeof(Transaction));
    return file.good();
}

// [Unit 5: File pointers seekg() and tellg(), read()]
// Jumps straight to record 'index' with seekg() instead of reading all records before it.
bool FileStorage::readTransaction(int index, Transaction& t) {
    ifstream file(path("transactions.dat").c_str(), ios::binary);
    file.seekg(0, ios::end);                                     // go to the end...
    long count = (long)file.tellg() / (long)sizeof(Transaction);   // ...file size / record size
    if (!file || index < 0 || index >= count) return false;
    file.seekg((long)index * sizeof(Transaction), ios::beg);     // move the "get" pointer
    file.read((char*)&t, sizeof(Transaction));
    return file.good();
}

// [Unit 5: Append mode ios::app] Every write goes to the end of the file; old lines are kept.
void FileStorage::writeLog(string line) {
    ofstream log(path("audit.log").c_str(), ios::app);
    log << line << "\n";
}
