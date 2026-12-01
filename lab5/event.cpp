#include "event.h"
#include <stdexcept>
#include <utility>

bool operator<(const Date& a, const Date& b) {
    if (a.year != b.year) {
        return a.year < b.year;
    }
    if (a.month != b.month) {
        return a.month < b.month;
    }
    return a.day < b.day;
}

bool operator==(const Date& a, const Date& b) {
    return a.year == b.year && a.month == b.month && a.day == b.day;
}

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int year, int month) {
    if (month == 2) {
        return is_leap_year(year) ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

bool is_valid_date(const Date& d) {
    if (d.month < 1 || d.month > 12) {
        return false;
    }
    return d.day >= 1 && d.day <= days_in_month(d.year, d.month);
}

int Event::alive_ = 0;

Event::Event(const std::string& name, const Date& date) : name_(name), date_(date) {
    if (!is_valid_date(date)) {
        throw std::invalid_argument("Event: invalid date");
    }
    alive_++;
}

Event::Event(const Date& date) : Event("", date) {
}

Event::Event(const Event& other) : name_(other.name_), date_(other.date_) {
    alive_++;
}

Event::Event(Event&& other) noexcept : name_(std::move(other.name_)), date_(other.date_) {
    alive_++;
}

Event::~Event() {
    alive_--;
}

const std::string& Event::name() const {
    return name_;
}

const Date& Event::date() const {
    return date_;
}

int Event::year() const {
    return date_.year;
}

int Event::month() const {
    return date_.month;
}

int Event::day() const {
    return date_.day;
}

bool Event::operator<(const Event& other) const {
    return date_ < other.date_;
}

bool Event::operator==(const Event& other) const {
    return !(*this < other) && !(other < *this);
}

int Event::aliveCount() {
    return alive_;
}

std::ostream& operator<<(std::ostream& out, const Event& event) {
    out << event.name() << " " << event.year() << " " << event.month() << " " << event.day();
    return out;
}
