#ifndef DATETIME_H
#define DATETIME_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <ctime>
#include <tuple>

using namespace std;

class Time {
protected:
    int hour;
    int minute;
    int second;

public:
    Time(int h = 0, int m = 0, int s = 0) : hour(h), minute(m), second(s) {}
    virtual ~Time() = default;

    void setHour(int h) { hour = h; }
    void setMinute(int m) { minute = m; }
    void setSecond(int s) { second = s; }

    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }
};

class DateTime : public Time {
private:
    int month;
    int day;
    int year;

    string getDayOfWeek() const {
        tm time_in = {};
        time_in.tm_year = year - 1900;
        time_in.tm_mon = month - 1;
        time_in.tm_mday = day;
        mktime(&time_in);
        const char* days[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
        return (time_in.tm_wday >= 0 && time_in.tm_wday < 7) ? days[time_in.tm_wday] : "Day";
    }

public:
    DateTime(int m = 1, int d = 1, int y = 2026, int h = 0, int min = 0, int s = 0)
        : Time(h, min, s), month(m), day(d), year(y) {}
    ~DateTime() override = default;

    static DateTime now() {
        time_t t = time(nullptr);
        tm* lt = localtime(&t);
        return DateTime(lt->tm_mon + 1, lt->tm_mday, lt->tm_year + 1900,
                        lt->tm_hour, lt->tm_min, lt->tm_sec);
    }

    void setMonth(int m) { month = m; }
    void setDay(int d) { day = d; }
    void setYear(int y) { year = y; }

    int getMonth() const { return month; }
    int getDay() const { return day; }
    int getYear() const { return year; }

    // Format: Sun 02/25/2026
    string toDisplayString() const {
        ostringstream oss;
        oss << getDayOfWeek() << " "
            << setfill('0') << setw(2) << month << "/"
            << setfill('0') << setw(2) << day << "/"
            << setw(4) << year;
        return oss.str();
    }

    // CSV format: dd/mm/yyyy hh:mm:ss
    string toCSVString() const {
        ostringstream oss;
        oss << setfill('0') << setw(2) << day << "/"
            << setfill('0') << setw(2) << month << "/"
            << setw(4) << year << " "
            << setfill('0') << setw(2) << hour << ":"
            << setfill('0') << setw(2) << minute << ":"
            << setfill('0') << setw(2) << second;
        return oss.str();
    }

    static DateTime fromCSVString(const string& str) {
        int d = 1, m = 1, y = 2026, h = 0, min = 0, s = 0;
        char sep;
        istringstream iss(str);
        iss >> d >> sep >> m >> sep >> y >> h >> sep >> min >> sep >> s;
        return DateTime(m, d, y, h, min, s);
    }

    auto asTuple() const { return tie(year, month, day, hour, minute, second); }
    bool operator==(const DateTime& o) const { return asTuple() == o.asTuple(); }
    bool operator!=(const DateTime& o) const { return asTuple() != o.asTuple(); }
    bool operator<(const DateTime& o)  const { return asTuple() < o.asTuple(); }
    bool operator>(const DateTime& o)  const { return asTuple() > o.asTuple(); }
    bool operator<=(const DateTime& o) const { return asTuple() <= o.asTuple(); }
    bool operator>=(const DateTime& o) const { return asTuple() >= o.asTuple(); }
};

#endif