#include "Date.h"
#include <stdexcept>
#include <iostream>

Date::Date() {
    year = 1901;
    month = day = 1;
}

int nDaysMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
std::string monthNames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

bool Date::valid(int aYear, int aMonth, int aDay) {
    if (aYear < 1901 || aMonth < 1 || aMonth > 12 || aDay < 0) return false;
    int leapDiff = (aYear % 4 == 0 && aMonth == 2 ) ? 1 : 0; 
    return (aDay <= nDaysMonth[aMonth-1] + leapDiff);
}

Date::Date(int aYear, int aMonth, int aDay) {
    if (valid(aYear, aMonth, aDay)) {
        year = aYear;
        month = aMonth;
        day = aDay;
    }
    else {
        throw std::invalid_argument("Not a valid date");
    }
}


const std::string Date::getDayOfWeek() const {
    int nYears, nLeapYears;
    std::string numToDay[]{"Sunday", "Monday","Tuesday","Wednesday", "Thursday", "Friday","Saturday"};

    nYears = year - 1901;
    nLeapYears = (year - 1901) / 4;
    int nDaysToMonth = 0;

    for (int i = 0; i < month - 1; i++) {
        nDaysToMonth = nDaysToMonth + nDaysMonth[i];
    }

    int dayOfWeek = (1 + nYears + nLeapYears + nDaysToMonth + day) %  7;
    return numToDay[dayOfWeek];
}

int daysInMonth(int year, int month) {
    int leapDiff = (year % 4 == 0 && month == 2 ) ? 1 : 0; 
    return nDaysMonth[month-1] + leapDiff;
}

void Date::advance(int n) {
    day = day + n;
    if (day > daysInMonth(year,month)) {
        while(day > daysInMonth(year,month))  {
            day -= daysInMonth(year,month) ;
            month++;
            if (month > 12) {month = 1; year++;}
        }    
    }
}
bool Date::same(const Date &d) const {
    return (year == d.year && month == d.month && day == d.day);
}

const std::string Date::toString() const {
    return monthNames[month-1] + " " + std::to_string(day) + ", " + std::to_string(year);
}
