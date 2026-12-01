#pragma once
#include <functional>
#include <istream>
#include <memory>
#include <string>
#include <vector>
#include "book_copy.h"
#include "criteria.h"

using CopyFactory = std::function<std::unique_ptr<BookCopy>(const BookInfo&, std::istream&)>;
using CriterionFactory = std::function<std::unique_ptr<CopyCriterion>(const std::string&)>;

struct CopyKind {
    std::string name;
    std::string prompt;
    CopyFactory create;
};

struct CriterionKind {
    std::string name;
    std::string prompt;
    CriterionFactory create;
};

class CopyKindRegistry {
public:
    void add(const std::string& name, const std::string& prompt, CopyFactory create);
    const std::vector<CopyKind>& kinds() const;

private:
    std::vector<CopyKind> kinds_;
};

class CriterionRegistry {
public:
    void add(const std::string& name, const std::string& prompt, CriterionFactory create);
    const std::vector<CriterionKind>& kinds() const;

private:
    std::vector<CriterionKind> kinds_;
};
