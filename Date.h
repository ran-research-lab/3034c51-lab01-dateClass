#ifndef DATE_H
#define DATE_H

#include <string>

class Date {
private:
    int year, month, day;
public:
    Date();
    Date(int aYear, int aMonth, int aDay);
    bool valid(int aYear, int aMonth, int aDay);
    const std::string getDayOfWeek() const;
    void advance(int n);
    const std::string toString() const;
    bool same(const Date &d) const;
};

#endif