#pragma once
#include <iostream>
#include <string>

struct Date {
    int year;
    int month;
    int day;
};

bool operator<(const Date& a, const Date& b);
bool operator==(const Date& a, const Date& b);
bool is_leap_year(int year);
int days_in_month(int year, int month);
bool is_valid_date(const Date& d);

class Event {
public:
    Event(const std::string& name, const Date& date);
    explicit Event(const Date& date);
    Event(const Event& other);
    Event(Event&& other) noexcept;
    Event& operator=(const Event& other) = default;
    Event& operator=(Event&& other) noexcept = default;
    ~Event();

    const std::string& name() const;
    const Date& date() const;
    int year() const;
    int month() const;
    int day() const;

    bool operator<(const Event& other) const;
    bool operator==(const Event& other) const;

    static int aliveCount();

private:
    std::string name_;
    Date date_;

    static int alive_;
};

std::ostream& operator<<(std::ostream& out, const Event& event);
