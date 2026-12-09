#include "CustomerUser.h"

using namespace std;

CustomerUser::CustomerUser(string username, unsigned long pinHash, int customerId)
    : User(username, pinHash) {   // [Unit 4: Base-class constructor call]
    this->customerId = customerId;
}
