#pragma once
#include <string>

struct BookInfo {
    int id;
    std::string title;
    std::string author;
    int year;
    int branchId;
};

class BookCopy {
public:
    explicit BookCopy(const BookInfo& info);
    virtual ~BookCopy() = default;

    int id() const;
    const std::string& title() const;
    const std::string& author() const;
    int year() const;
    int branchId() const;
    const BookInfo& info() const;
    void setInfo(const BookInfo& info);

    virtual std::string kindName() const = 0;
    virtual int maxLoanDays() const = 0;
    virtual int maxActiveLoans() const = 0;
    virtual std::string details() const = 0;

private:
    BookInfo info_;
};
