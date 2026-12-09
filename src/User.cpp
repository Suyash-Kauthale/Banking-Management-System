#include "User.h"
#include "Validation.h"

using namespace std;

User::User(string username, unsigned long pinHash) {
    this->username = username;
    this->pinHash = pinHash;
}

// djb2 hash: start at 5381, then for every character multiply by 33 and add it.
// It only avoids storing plain PINs - NOT real security (only 10000 PINs exist).
unsigned long User::hashPin(string pin) {
    unsigned long hash = 5381;
    for (int i = 0; i < (int)pin.length(); i++) {
        hash = hash * 33 + pin[i];
    }
    return hash;
}

bool User::isValidPin(string pin) {
    return pin.length() == 4 && isAllDigits(pin);
}
