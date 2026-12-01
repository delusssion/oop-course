#pragma once
#include <iostream>
#include <string>
#include "library_commands.h"
#include "library_queries.h"
#include "registries.h"

class ConsoleMenu {
public:
    ConsoleMenu(LibraryCommands& commands, const LibraryQueries& queries,
                const CopyKindRegistry& copyKinds, const CriterionRegistry& criteria,
                std::istream& in, std::ostream& out);

    void run();

private:
    void printMenu() const;
    bool handle(int choice);

    void showBranches();
    void addBranch();
    void showCopies();
    void addCopy();
    void findCopy();
    void updateCopy();
    void removeCopy();
    void lend();
    void returnLoan();
    void showLoans();
    void search();
    void countByCriterion();
    void loanStatistics();
    void topNewest();
    void removeByCriterion();

    void printCopy(const BookCopy& copy) const;
    BookInfo readInfo(int id);
    std::unique_ptr<CopyCriterion> chooseCriterion();

    std::string readLine(const std::string& prompt);
    int readInt(const std::string& prompt);

    LibraryCommands& commands_;
    const LibraryQueries& queries_;
    const CopyKindRegistry& copyKinds_;
    const CriterionRegistry& criteria_;
    std::istream& in_;
    std::ostream& out_;
};
