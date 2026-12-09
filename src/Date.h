#ifndef DATE_H
#define DATE_H

#include <iostream>

// Only three ints (no strings or pointers), so a Date inside a Transaction
// can be written to a binary file as raw bytes.
class Date {
private:
    int day;
    int month;
    int year;

public:
    Date();                     // [Unit 3: Default constructor]
    Date(int d, int m, int y);  // [Unit 3: Parameterized constructor]
    static Date today();   // [Unit 2: Static member function]

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }

    // [Unit 3: Operator overloading]
    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Date& date);   // [Unit 2: Friend] dd/mm/yyyy
};

#endif
