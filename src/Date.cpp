#include "Date.h"
#include <iomanip>
#include <ctime>

using namespace std;

Date::Date() {
    day = 1;
    month = 1;
    year = 2000;
}

Date::Date(int d, int m, int y) {
    day = d;
    month = m;
    year = y;
}

// Today's date from the computer's clock.
Date Date::today() {
    time_t now = time(0);
    tm* local = localtime(&now);
    return Date(local->tm_mday, local->tm_mon + 1, local->tm_year + 1900);
}

// [Unit 3: Overloaded operator<] Compare year first, then month, then day.
bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator==(const Date& other) const {   // [Unit 3: Overloaded operator==]
    return day == other.day && month == other.month && year == other.year;
}

// [Unit 3: Overloaded operator<<] 'right' is needed: if the stream is left-aligned, 8 would print as "80".
ostream& operator<<(ostream& out, const Date& date) {
    out << right << setfill('0') << setw(2) << date.day << "/" << setw(2) << date.month
        << "/" << setw(4) << date.year << setfill(' ');
    return out;
}
