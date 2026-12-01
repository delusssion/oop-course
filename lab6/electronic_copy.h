#pragma once
#include <istream>
#include <memory>
#include "book_copy.h"

class ElectronicCopy : public BookCopy {
public:
    ElectronicCopy(const BookInfo& info, const std::string& format, int licenses);

    const std::string& format() const;
    int licenses() const;

    std::string kindName() const override;
    int maxLoanDays() const override;
    int maxActiveLoans() const override;
    std::string details() const override;

    static std::unique_ptr<BookCopy> read(const BookInfo& info, std::istream& in);

private:
    std::string format_;
    int licenses_;
};
