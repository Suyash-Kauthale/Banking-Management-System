#include <iostream>
#include "FileStorage.h"
#include "Bank.h"
#include "ConsoleUI.h"

using namespace std;

int main() {
    try {   // [Unit 6: Exception handling]
        FileStorage storage("data");   // [Unit 6: Dependency Inversion] to store data elsewhere, only this line changes
        Bank bank(&storage);
        if (!bank.loadData()) {
            cout << "Could not load the saved data.\n";
            return 1;
        }
        ConsoleUI ui(bank);
        ui.run();
    } catch (BankException& e) {   // last safety net: ConsoleUI catches expected errors itself
        cout << "\nUnexpected error: " << e.message() << "\n";
        return 1;
    } catch (...) {                // "..." catches any type, e.g. bad_alloc (out of memory)
        cout << "\nUnexpected error. The program has to stop.\n";
        return 1;
    }
    return 0;
}
