#pragma once
#include <cstddef>
#include <vector>
#include "criteria.h"
#include "library_data.h"

class LibraryQueries {
public:
    explicit LibraryQueries(const LibraryData& data);

    const BookCopy* findCopy(int id) const;
    const Branch* findBranch(int id) const;

    std::vector<const BookCopy*> allCopies() const;
    std::vector<Branch> allBranches() const;
    std::vector<Loan> allLoans() const;

    std::vector<const BookCopy*> select(const CopyCriterion& criterion) const;
    std::size_t count(const CopyCriterion& criterion) const;
    std::size_t activeLoans(int copyId) const;

    int totalLoanDays() const;
    double averageLoanDays() const;
    std::vector<const BookCopy*> topNewest(std::size_t n) const;

private:
    const LibraryData& data_;
};
