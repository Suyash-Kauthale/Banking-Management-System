#include "Validation.h"
#include <sstream>
#include <iomanip>
#include <cstdlib>   // atoi(), atof()

using namespace std;

string trim(string text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool isAllDigits(string text) {
    if (text == "") return false;
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') return false;
    }
    return true;
}

// Rejects "1e3", "-5", "inf" and other things that atof() would accept.
bool isPlainNumber(string text) {
    int digits = 0, dots = 0;
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= '0' && text[i] <= '9') digits++;
        else if (text[i] == '.') dots++;
        else return false;
    }
    return digits > 0 && dots <= 1;
}

bool hasAtMostTwoDecimals(string text) {
    size_t dot = text.find('.');
    return dot == string::npos || text.length() - dot - 1 <= 2;
}

string amountError(string text, double minimum) {
    double value = atof(text.c_str());
    if (!isPlainNumber(text)) return "Please enter a number, for example 500 or 250.75";
    if (!hasAtMostTwoDecimals(text)) return "At most 2 decimal places (paise) are allowed.";
    if (value < minimum) return "The amount must be at least Rs. " + moneyText(minimum) + ".";
    if (value > MAX_AMOUNT) return "The amount cannot be more than Rs. " + moneyText(MAX_AMOUNT) + ".";
    return "";
}

bool parseWholeNumber(string text, int& value) {
    if (!isAllDigits(text) || text.length() > 9) return false;   // 9 digits always fit in an int
    value = atoi(text.c_str());
    return true;
}

bool isValidPhone(string phone) {
    return phone.length() == 10 && isAllDigits(phone);
}

// Commas separate the fields in our files, and a new line would split a record.
bool isValidName(string name) {
    if (name == "" || (int)name.length() > MAX_TEXT_LENGTH) return false;
    for (int i = 0; i < (int)name.length(); i++) {
        if (name[i] == ',' || name[i] == '\n' || name[i] == '\r') return false;
    }
    return true;
}

bool isValidUsername(string username) {
    return isValidName(username) && username.find(' ') == string::npos;
}

string toText(int value) {
    ostringstream out;
    out << value;
    return out.str();
}

string moneyText(double value) {
    ostringstream out;
    out << fixed << setprecision(2) << value;
    return out.str();
}
