#pragma once
#include <map>
#include <memory>
#include <vector>
#include "book_copy.h"
#include "branch.h"
#include "loan.h"

struct LibraryData {
    std::map<int, std::unique_ptr<BookCopy>> copies;
    std::map<int, Branch> branches;
    std::vector<Loan> loans;
    int nextLoanId = 1;
};
