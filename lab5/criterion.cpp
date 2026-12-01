#include "criterion.h"

DateRangeCriterion::DateRangeCriterion(const Date& from, const Date& to) : from_(from), to_(to) {
}

bool DateRangeCriterion::matches(const Event& event) const {
    return !(event.date() < from_) && event.date() < to_;
}

bool AllEventsCriterion::matches(const Event&) const {
    return true;
}

YearCriterion::YearCriterion(int year) : year_(year) {
}

bool YearCriterion::matches(const Event& event) const {
    return event.year() == year_;
}
