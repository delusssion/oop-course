#include "library_queries.h"
#include <algorithm>
#include <iterator>
#include <numeric>

LibraryQueries::LibraryQueries(const LibraryData& data) : data_(data) {
}

const BookCopy* LibraryQueries::findCopy(int id) const {
    auto it = data_.copies.find(id);
    if (it == data_.copies.end()) {
        return nullptr;
    }
    return it->second.get();
}

const Branch* LibraryQueries::findBranch(int id) const {
    auto it = data_.branches.find(id);
    if (it == data_.branches.end()) {
        return nullptr;
    }
    return &it->second;
}

std::vector<const BookCopy*> LibraryQueries::allCopies() const {
    std::vector<const BookCopy*> result;
    for (const auto& [id, copy] : data_.copies) {
        result.push_back(copy.get());
    }
    return result;
}

std::vector<Branch> LibraryQueries::allBranches() const {
    std::vector<Branch> result;
    for (const auto& [id, branch] : data_.branches) {
        result.push_back(branch);
    }
    return result;
}

std::vector<Loan> LibraryQueries::allLoans() const {
    return data_.loans;
}

std::vector<const BookCopy*> LibraryQueries::select(const CopyCriterion& criterion) const {
    std::vector<const BookCopy*> all = allCopies();
    std::vector<const BookCopy*> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
                 [&criterion](const BookCopy* copy) { return criterion.matches(*copy); });
    return result;
}

std::size_t LibraryQueries::count(const CopyCriterion& criterion) const {
    return std::count_if(data_.copies.begin(), data_.copies.end(),
                         [&criterion](const auto& item) { return criterion.matches(*item.second); });
}

std::size_t LibraryQueries::activeLoans(int copyId) const {
    return std::count_if(data_.loans.begin(), data_.loans.end(),
                         [copyId](const Loan& loan) { return loan.copyId == copyId; });
}

int LibraryQueries::totalLoanDays() const {
    return std::accumulate(data_.loans.begin(), data_.loans.end(), 0,
                           [](int sum, const Loan& loan) { return sum + loan.days; });
}

double LibraryQueries::averageLoanDays() const {
    if (data_.loans.empty()) {
        return 0.0;
    }
    return static_cast<double>(totalLoanDays()) / data_.loans.size();
}

std::vector<const BookCopy*> LibraryQueries::topNewest(std::size_t n) const {
    std::vector<const BookCopy*> result = allCopies();
    std::stable_sort(result.begin(), result.end(),
                     [](const BookCopy* a, const BookCopy* b) { return a->year() > b->year(); });
    if (result.size() > n) {
        result.resize(n);
    }
    return result;
}
