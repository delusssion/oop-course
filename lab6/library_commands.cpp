#include "library_commands.h"
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

LibraryCommands::LibraryCommands(LibraryData& data) : data_(data) {
}

void LibraryCommands::addBranch(const Branch& branch) {
    if (branch.name.empty()) {
        throw std::invalid_argument("у филиала должно быть название");
    }
    if (data_.branches.count(branch.id) > 0) {
        throw std::invalid_argument("филиал с таким номером уже есть");
    }
    data_.branches[branch.id] = branch;
}

void LibraryCommands::addCopy(std::unique_ptr<BookCopy> copy) {
    if (!copy) {
        throw std::invalid_argument("пустая копия");
    }
    if (data_.copies.count(copy->id()) > 0) {
        throw std::invalid_argument("копия с таким id уже есть");
    }
    if (data_.branches.count(copy->branchId()) == 0) {
        throw std::invalid_argument("нет такого филиала");
    }
    int id = copy->id();
    data_.copies[id] = std::move(copy);
}

void LibraryCommands::updateCopy(const BookInfo& info) {
    auto it = data_.copies.find(info.id);
    if (it == data_.copies.end()) {
        throw std::invalid_argument("нет копии с таким id");
    }
    if (data_.branches.count(info.branchId) == 0) {
        throw std::invalid_argument("нет такого филиала");
    }
    it->second->setInfo(info);
}

void LibraryCommands::removeCopy(int id) {
    if (data_.copies.erase(id) == 0) {
        throw std::invalid_argument("нет копии с таким id");
    }
    removeLoansOf(id);
}

void LibraryCommands::lend(int copyId, const std::string& reader, int days) {
    auto it = data_.copies.find(copyId);
    if (it == data_.copies.end()) {
        throw std::invalid_argument("нет копии с таким id");
    }
    const BookCopy& copy = *it->second;
    if (reader.empty()) {
        throw std::invalid_argument("нужно имя читателя");
    }
    if (days < 1 || days > copy.maxLoanDays()) {
        throw std::invalid_argument("срок выдачи должен быть от 1 до " + std::to_string(copy.maxLoanDays()) + " дней");
    }
    long active = std::count_if(data_.loans.begin(), data_.loans.end(),
                                [copyId](const Loan& loan) { return loan.copyId == copyId; });
    if (active >= copy.maxActiveLoans()) {
        throw std::invalid_argument("копия уже выдана максимальное число раз");
    }
    data_.loans.push_back(Loan{data_.nextLoanId, copyId, reader, days});
    data_.nextLoanId++;
}

void LibraryCommands::returnLoan(int loanId) {
    auto it = std::find_if(data_.loans.begin(), data_.loans.end(),
                           [loanId](const Loan& loan) { return loan.id == loanId; });
    if (it == data_.loans.end()) {
        throw std::invalid_argument("нет выдачи с таким номером");
    }
    data_.loans.erase(it);
}

std::size_t LibraryCommands::removeWhere(const CopyCriterion& criterion) {
    std::vector<int> ids;
    for (const auto& [id, copy] : data_.copies) {
        if (criterion.matches(*copy)) {
            ids.push_back(id);
        }
    }
    for (int id : ids) {
        removeCopy(id);
    }
    return ids.size();
}

void LibraryCommands::removeLoansOf(int copyId) {
    std::erase_if(data_.loans, [copyId](const Loan& loan) { return loan.copyId == copyId; });
}
