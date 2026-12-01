#include "criteria.h"
#include <stdexcept>

ByBranch::ByBranch(int branchId) : branchId_(branchId) {
}

bool ByBranch::matches(const BookCopy& copy) const {
    return copy.branchId() == branchId_;
}

std::unique_ptr<CopyCriterion> ByBranch::fromText(const std::string& text) {
    int branchId = 0;
    try {
        branchId = std::stoi(text);
    } catch (const std::exception&) {
        throw std::invalid_argument("номер филиала должен быть целым числом");
    }
    return std::make_unique<ByBranch>(branchId);
}

ByAuthor::ByAuthor(const std::string& author) : author_(author) {
}

bool ByAuthor::matches(const BookCopy& copy) const {
    return copy.author() == author_;
}

std::unique_ptr<CopyCriterion> ByAuthor::fromText(const std::string& text) {
    return std::make_unique<ByAuthor>(text);
}
