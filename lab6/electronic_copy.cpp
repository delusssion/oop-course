#include "electronic_copy.h"
#include <stdexcept>

ElectronicCopy::ElectronicCopy(const BookInfo& info, const std::string& format, int licenses)
    : BookCopy(info), format_(format), licenses_(licenses) {
    if (format.empty() || licenses <= 0) {
        throw std::invalid_argument("нужен формат и число лицензий больше 0");
    }
}

const std::string& ElectronicCopy::format() const {
    return format_;
}

int ElectronicCopy::licenses() const {
    return licenses_;
}

std::string ElectronicCopy::kindName() const {
    return "электронная";
}

int ElectronicCopy::maxLoanDays() const {
    return 30;
}

int ElectronicCopy::maxActiveLoans() const {
    return licenses_;
}

std::string ElectronicCopy::details() const {
    return "формат: " + format_ + ", лицензий: " + std::to_string(licenses_);
}

std::unique_ptr<BookCopy> ElectronicCopy::read(const BookInfo& info, std::istream& in) {
    std::string format;
    int licenses = 0;
    if (!(in >> format >> licenses)) {
        throw std::invalid_argument("нужно: формат и целое число лицензий");
    }
    return std::make_unique<ElectronicCopy>(info, format, licenses);
}
