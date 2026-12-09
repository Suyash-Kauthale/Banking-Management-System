#include "Bank.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include "FixedDepositAccount.h"
#include "Admin.h"
#include "CustomerUser.h"
#include "Templates.h"
#include "Validation.h"   // toText(), moneyText()
#include <algorithm>      // sort()
#include <sstream>
#include <cstring>        // strcmp()
#include <cmath>          // floor()

using namespace std;

// [Unit 3: Comparator function for sort()] Plain comparator for sort(). The vector holds Account*, so we must say how to
// compare two pointers: by the balance they point to, lowest first.
bool compareByBalance(Account* a, Account* b) {
    return a->getBalance() < b->getBalance();
}

// The most an account allows, never shown as a negative number.
double safeMax(Account* account) {
    if (account->maxWithdrawal() < 0) return 0;
    return account->maxWithdrawal();
}

Bank::Bank(Storage* storage) {
    this->storage = storage;
    saveFailed = false;
}

// [Unit 3: Destructor] [Unit 2: delete] Bank created every Account and User with new, so it deletes them.
Bank::~Bank() {
    deleteAll(accounts);   // [Unit 6: Template] version for Account*
    deleteAll(users);      // template version for User*
}

bool Bank::loadData() {
    if (storage == NULL) return true;
    if (!storage->loadAll(customers, accounts, transactions, users)) return false;

    // Rebuild which accounts belong to which customer from each account's customerId.
    for (int i = 0; i < (int)accounts.size(); i++) {
        Customer* customer = findCustomer(accounts[i]->getCustomerId());
        if (customer != NULL) customer->addAccount(accounts[i]->getAccountNumber());
    }
    // A closed account is only in transactions.dat, but its number must never be reused.
    for (int i = 0; i < (int)transactions.size(); i++) {
        Account::reserveAccountNumber(transactions[i].getAccountNumber());
    }
    return true;
}

// ------------------------------------------------------- private helpers

void Bank::recordTransaction(int accountNumber, const char* type, double amount, double balanceAfter, int otherAccount) {
    // The id = position in the list = record number in transactions.dat
    Transaction t((int)transactions.size(), accountNumber, type, amount, balanceAfter,
                  otherAccount, Date::today());
    transactions.push_back(t);
    if (storage != NULL && !storage->writeTransaction(t)) saveFailed = true;

    string message = string(type) + " account=" + toText(accountNumber) + " amount=" + moneyText(amount);
    if (otherAccount != 0) message += " other=" + toText(otherAccount);
    log(message);
}

// Bank does not ask which type the account is: any amount taken on top of what
// was expected (the Fixed Deposit penalty) is recorded as PENALTY.
void Bank::recordPenalty(Account* account, double balanceWithoutPenalty) {
    double penalty = balanceWithoutPenalty - account->getBalance();
    if (penalty > 0.005) {
        recordTransaction(account->getAccountNumber(), "PENALTY", penalty, account->getBalance(), 0);
    }
}

Account* Bank::getAccountOrThrow(int accountNumber) {
    Account* account = findAccount(accountNumber);
    if (account == NULL) throw AccountNotFoundException(accountNumber);   // [Unit 6: throw]
    return account;
}

void Bank::checkAmount(double amount) {
    if (amount <= 0) throw InvalidAmountException("The amount must be more than zero.");
}

// One line in the audit log, starting with today's date.
void Bank::log(string message) {
    if (storage == NULL) return;
    ostringstream line;
    line << Date::today() << " " << message;
    storage->writeLog(line.str());
}

void Bank::save() {
    if (storage != NULL && !storage->saveAll(customers, accounts, users)) saveFailed = true;
}

bool Bank::takeSaveError() {
    bool failed = saveFailed;
    saveFailed = false;
    return failed;
}

// ---------------------------------------------------- customers and users

int Bank::addCustomer(string name, string phone, string username, string pin) {
    // Bank checks again itself: it must never trust the UI (and commas would break the files).
    if (!isValidName(name) || !isValidPhone(phone) || !isValidUsername(username))
        throw BankException("Invalid name, phone or username.");
    if (usernameExists(username)) throw BankException("That username is already taken.");
    if (!User::isValidPin(pin)) throw BankException("A PIN must be exactly 4 digits.");

    Customer customer(name, phone);
    customers.push_back(customer);
    users.push_back(new CustomerUser(username, User::hashPin(pin), customer.getId()));
    log("NEW_CUSTOMER " + username);
    save();
    return customer.getId();
}

// Returns a pointer into the vector: use it straight away, it becomes invalid
// when more customers are added.
Customer* Bank::findCustomer(int customerId) {
    for (int i = 0; i < (int)customers.size(); i++) {
        if (customers[i].getId() == customerId) return &customers[i];
    }
    return NULL;
}

bool Bank::usernameExists(string username) const {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->getUsername() == username) return true;
    }
    return false;
}

User* Bank::login(string username, string pin) {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->getUsername() == username && users[i]->checkPin(pin)) {
            log("LOGIN " + username);
            return users[i];
        }
    }
    log("LOGIN_FAILED " + username);
    return NULL;
}

void Bank::changePin(User* user, string oldPin, string newPin) {
    if (user == NULL || !user->checkPin(oldPin))
        throw BankException("Current PIN is wrong. PIN not changed.");
    if (!User::isValidPin(newPin)) throw BankException("A PIN must be exactly 4 digits.");
    user->setPin(newPin);
    log("PIN_CHANGED " + user->getUsername());
    save();
}

// On the first run nobody could log in, so a default admin is created.
bool Bank::createDefaultAdminIfNeeded() {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->isAdmin()) return false;
    }
    users.push_back(new Admin("admin", User::hashPin("1234")));
    log("DEFAULT_ADMIN_CREATED");
    save();
    return true;
}

// ---------------------------------------------------------------- accounts

int Bank::openAccount(int customerId, string type, double initialDeposit) {
    Customer* customer = findCustomer(customerId);
    if (customer == NULL) throw BankException("No customer with that ID.");
    if (initialDeposit < 0) throw InvalidAmountException("The opening deposit cannot be negative.");

    Account* account = NULL;
    if (type == "Savings") {
        if (initialDeposit < SavingsAccount::MIN_BALANCE)
            throw InvalidAmountException("A savings account needs at least Rs. 1000.00 to open.");
        account = new SavingsAccount(customerId, initialDeposit);   // [Unit 2: new] [Unit 4: base pointer, derived object]
    } else if (type == "Current") {
        account = new CurrentAccount(customerId, initialDeposit);
    } else if (type == "FixedDeposit") {
        if (initialDeposit <= 0)
            throw InvalidAmountException("A fixed deposit needs an amount above zero.");
        account = new FixedDepositAccount(customerId, initialDeposit);
    } else {
        throw BankException("Unknown account type.");
    }

    int number = account->getAccountNumber();
    accounts.push_back(account);
    customer->addAccount(number);
    log("OPEN_ACCOUNT " + type + " account=" + toText(number) + " customer=" + toText(customerId));
    if (initialDeposit > 0) recordTransaction(number, "OPENING", initialDeposit, initialDeposit, 0);
    save();
    return number;
}

// The remaining balance is paid out. An overdrawn account cannot be closed.
void Bank::closeAccount(int accountNumber) {
    Account* account = getAccountOrThrow(accountNumber);
    if (account->getBalance() < 0)
        throw BankException("The account is overdrawn. The overdraft must be repaid before closing.");
    if (account->getBalance() > 0)
        recordTransaction(accountNumber, "CLOSING", account->getBalance(), 0, 0);

    Customer* customer = findCustomer(account->getCustomerId());
    if (customer != NULL) customer->removeAccount(accountNumber);
    for (int i = 0; i < (int)accounts.size(); i++) {
        if (accounts[i] == account) {
            accounts.erase(accounts.begin() + i);   // remove the pointer...
            break;
        }
    }
    delete account;                                 // ...and free the object [Unit 2: delete]
    log("CLOSE_ACCOUNT account=" + toText(accountNumber));
    save();
}

Account* Bank::findAccount(int accountNumber) {
    for (int i = 0; i < (int)accounts.size(); i++) {
        if (accounts[i]->getAccountNumber() == accountNumber) return accounts[i];
    }
    return NULL;
}

vector<Account*> Bank::getAccountsOfCustomer(int customerId) const {
    vector<Account*> result;
    for (int i = 0; i < (int)accounts.size(); i++) {
        if (accounts[i]->getCustomerId() == customerId) result.push_back(accounts[i]);
    }
    return result;
}

// Sorts a COPY of the pointer list, so the original order stays the same.
vector<Account*> Bank::getAccountsSortedByBalance() const {
    vector<Account*> sorted = accounts;
    sort(sorted.begin(), sorted.end(), compareByBalance);
    return sorted;
}

// ------------------------------------------------------------------- money

void Bank::deposit(int accountNumber, double amount) {
    Account* account = getAccountOrThrow(accountNumber);
    checkAmount(amount);
    account->deposit(amount);
    recordTransaction(accountNumber, "DEPOSIT", amount, account->getBalance(), 0);
    save();
}

// [Unit 4: Run-time polymorphism] withdraw() is virtual, so the rule of the real account type is used.
void Bank::withdraw(int accountNumber, double amount) {
    Account* account = getAccountOrThrow(accountNumber);
    checkAmount(amount);
    double expected = account->getBalance() - amount;
    if (!account->withdraw(amount)) throw InsufficientFundsException(safeMax(account));
    recordTransaction(accountNumber, "WITHDRAW", amount, expected, 0);
    recordPenalty(account, expected);
    save();
}

// [Unit 6: Exceptions] Everything is checked BEFORE any balance changes, so a transfer is never half-done.
void Bank::transfer(int fromAccount, int toAccount, double amount) {
    if (fromAccount == toAccount) throw BankException("You cannot transfer to the same account.");
    checkAmount(amount);
    Account* from = getAccountOrThrow(fromAccount);
    Account* to = getAccountOrThrow(toAccount);
    if (!from->canWithdraw(amount)) throw InsufficientFundsException(safeMax(from));

    double expected = from->getBalance() - amount;
    from->withdraw(amount);
    to->deposit(amount);
    recordTransaction(fromAccount, "TRANSFER_OUT", amount, expected, toAccount);
    recordTransaction(toAccount, "TRANSFER_IN", amount, to->getBalance(), fromAccount);
    recordPenalty(from, expected);
    save();
}

// ------------------------------------------------------------ transactions

// [Unit 2: Array of objects] Copies up to maxCount newest transactions of one account into the array
// 'result' (newest first) and returns how many. The caller makes the array.
int Bank::getLastTransactions(int accountNumber, Transaction* result, int maxCount) const {
    int count = 0;
    for (int i = (int)transactions.size() - 1; i >= 0 && count < maxCount; i--) {
        if (transactions[i].getAccountNumber() == accountNumber) result[count++] = transactions[i];
    }
    return count;
}

// Reads one transaction straight from the binary file.
bool Bank::findTransactionInFile(int id, Transaction& result) {
    return storage != NULL && storage->readTransaction(id, result);
}

int Bank::countTransactionsOn(const Date& day) const {
    int count = 0;
    for (int i = 0; i < (int)transactions.size(); i++) {
        if (transactions[i].getDate() == day) count++;   // [Unit 3: Overloaded operator==]
    }
    return count;
}

// ------------------------------------------------------- interest and report

// [Unit 4: Run-time polymorphism] interestRate() is virtual, so each type uses its own rate (Current earns 0).
// Allowed once per calendar year: returns -1 if this year's interest exists.
int Bank::postYearlyInterest(double& totalPosted) {
    totalPosted = 0;
    int thisYear = Date::today().getYear();
    for (int i = 0; i < (int)transactions.size(); i++) {
        if (strcmp(transactions[i].getType(), "INTEREST") == 0 &&
            transactions[i].getDate().getYear() == thisYear) return -1;
    }

    int paid = 0;
    for (int i = 0; i < (int)accounts.size(); i++) {
        Account* account = accounts[i];
        double interest = account->getBalance() * account->interestRate() / 100;
        interest = floor(interest * 100 + 0.5) / 100;   // round to whole paise
        if (interest >= 0.01) {                          // nothing on 0 or negative balances
            account->deposit(interest);
            recordTransaction(account->getAccountNumber(), "INTEREST", interest, account->getBalance(), 0);
            totalPosted += interest;
            paid++;
        }
    }
    log("INTEREST_POSTED accounts=" + toText(paid) + " total=" + moneyText(totalPosted));
    save();
    return paid;
}

// [Unit 4: Virtual type()] Groups accounts by type(), so a new account type appears in the report by itself.
vector<TypeSummary> Bank::getSummaryByType() const {
    vector<TypeSummary> result;
    for (int i = 0; i < (int)accounts.size(); i++) {
        int j = 0;
        while (j < (int)result.size() && result[j].type != accounts[i]->type()) j++;
        if (j == (int)result.size()) {   // first account of this type
            TypeSummary line = { accounts[i]->type(), 0, 0 };
            result.push_back(line);
        }
        result[j].count++;
        result[j].total += accounts[i]->getBalance();
    }
    return result;
}

// Money owed to the bank by overdrawn accounts.
double Bank::getTotalOverdraft() const {
    double total = 0;
    for (int i = 0; i < (int)accounts.size(); i++) {
        if (accounts[i]->getBalance() < 0) total -= accounts[i]->getBalance();
    }
    return total;
}
