#ifndef DATE_H
#define DATE_H

class Date {
public:
    Date(int year = 2026, int month = 1, int day = 1);

    int year() const;
    int month() const;
    int day() const;

    static bool isDate(int year, int month, int day);

private:
    int year_;
    int month_;
    int day_;
};

#endif