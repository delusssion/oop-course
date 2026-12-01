#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include "criteria.h"
#include "library_data.h"

class LibraryCommands {
public:
    explicit LibraryCommands(LibraryData& data);

    void addBranch(const Branch& branch);
    void addCopy(std::unique_ptr<BookCopy> copy);
    void updateCopy(const BookInfo& info);
    void removeCopy(int id);
    void lend(int copyId, const std::string& reader, int days);
    void returnLoan(int loanId);
    std::size_t removeWhere(const CopyCriterion& criterion);

private:
    void removeLoansOf(int copyId);

    LibraryData& data_;
};
