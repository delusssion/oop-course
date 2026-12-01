#pragma once
#include <memory>
#include <string>
#include "book_copy.h"

class CopyCriterion {
public:
    virtual ~CopyCriterion() = default;
    virtual bool matches(const BookCopy& copy) const = 0;
};

class ByBranch : public CopyCriterion {
public:
    explicit ByBranch(int branchId);
    bool matches(const BookCopy& copy) const override;

    static std::unique_ptr<CopyCriterion> fromText(const std::string& text);

private:
    int branchId_;
};

class ByAuthor : public CopyCriterion {
public:
    explicit ByAuthor(const std::string& author);
    bool matches(const BookCopy& copy) const override;

    static std::unique_ptr<CopyCriterion> fromText(const std::string& text);

private:
    std::string author_;
};
