#pragma once
#include "event.h"

class EventCriterion {
public:
    virtual ~EventCriterion() = default;
    virtual bool matches(const Event& event) const = 0;
};

class DateRangeCriterion : public EventCriterion {
public:
    DateRangeCriterion(const Date& from, const Date& to);
    bool matches(const Event& event) const override;

private:
    Date from_;
    Date to_;
};

class AllEventsCriterion : public EventCriterion {
public:
    bool matches(const Event& event) const override;
};

class YearCriterion : public EventCriterion {
public:
    explicit YearCriterion(int year);
    bool matches(const Event& event) const override;

private:
    int year_;
};
