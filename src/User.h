#ifndef USER_H
#define USER_H

#include <string>
#include "Account.h"

// [Unit 4: Abstract base class] For anyone who can log in. Only a hash of the PIN is stored.
class User {
protected:   // [Unit 1: Encapsulation]
    std::string username;
    unsigned long pinHash;

public:
    User(std::string username, unsigned long pinHash);
    virtual ~User() {}   // [Unit 4: Virtual destructor]

    std::string getUsername() const { return username; }
    unsigned long getPinHash() const { return pinHash; }
    bool checkPin(std::string pin) const { return hashPin(pin) == pinHash; }
    void setPin(std::string newPin) { pinHash = hashPin(newPin); }

    // [Unit 4: Pure virtual functions, run-time polymorphism] Each kind of user answers these differently.
    virtual std::string role() const = 0;
    virtual bool isAdmin() const = 0;
    virtual int getCustomerId() const = 0;
    virtual bool canAccessAccount(const Account& account) const = 0;

    static unsigned long hashPin(std::string pin);   // [Unit 2: Static member functions]
    static bool isValidPin(std::string pin);
};

#endif
