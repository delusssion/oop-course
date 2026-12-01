#pragma once
#include <istream>
#include <memory>
#include "book_copy.h"

class PrintedCopy : public BookCopy {
public:
    PrintedCopy(const BookInfo& info, int pages);

    int pages() const;

    std::string kindName() const override;
    int maxLoanDays() const override;
    int maxActiveLoans() const override;
    std::string details() const override;

    static std::unique_ptr<BookCopy> read(const BookInfo& info, std::istream& in);

private:
    int pages_;
};
