#include "printed_copy.h"
#include <stdexcept>

PrintedCopy::PrintedCopy(const BookInfo& info, int pages) : BookCopy(info), pages_(pages) {
    if (pages <= 0) {
        throw std::invalid_argument("число страниц должно быть больше 0");
    }
}

int PrintedCopy::pages() const {
    return pages_;
}

std::string PrintedCopy::kindName() const {
    return "печатная";
}

int PrintedCopy::maxLoanDays() const {
    return 14;
}

int PrintedCopy::maxActiveLoans() const {
    return 1;
}

std::string PrintedCopy::details() const {
    return "страниц: " + std::to_string(pages_);
}

std::unique_ptr<BookCopy> PrintedCopy::read(const BookInfo& info, std::istream& in) {
    int pages = 0;
    if (!(in >> pages)) {
        throw std::invalid_argument("нужно целое число страниц");
    }
    return std::make_unique<PrintedCopy>(info, pages);
}
