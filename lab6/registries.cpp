#include "registries.h"
#include <utility>

void CopyKindRegistry::add(const std::string& name, const std::string& prompt, CopyFactory create) {
    kinds_.push_back(CopyKind{name, prompt, std::move(create)});
}

const std::vector<CopyKind>& CopyKindRegistry::kinds() const {
    return kinds_;
}

void CriterionRegistry::add(const std::string& name, const std::string& prompt, CriterionFactory create) {
    kinds_.push_back(CriterionKind{name, prompt, std::move(create)});
}

const std::vector<CriterionKind>& CriterionRegistry::kinds() const {
    return kinds_;
}
