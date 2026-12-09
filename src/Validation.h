#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

// Plain input-checking and text functions, used by ConsoleUI, User, BankException
// and Bank. They never print.

const double MAX_AMOUNT = 10000000.0;   // Rs. 1 crore per transaction
const int MAX_TEXT_LENGTH = 30;         // names and usernames

std::string trim(std::string text);           // removes spaces at both ends
bool isAllDigits(std::string text);           // not empty, only 0-9
bool isPlainNumber(std::string text);         // digits and at most one '.', e.g. "250.75"
bool hasAtMostTwoDecimals(std::string text);  // paise
std::string amountError(std::string text, double minimum);   // "" if the amount is fine
bool parseWholeNumber(std::string text, int& value);         // at most 9 digits
bool isValidPhone(std::string phone);         // exactly 10 digits
bool isValidName(std::string name);           // 1 to 30 characters, no commas
bool isValidUsername(std::string username);   // a valid name without spaces
std::string toText(int value);                // 1001 -> "1001"
std::string moneyText(double value);          // 2.5  -> "2.50"

#endif
