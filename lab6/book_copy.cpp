#include "book_copy.h"
#include <stdexcept>

BookCopy::BookCopy(const BookInfo& info) : info_(info) {
    setInfo(info);
}

int BookCopy::id() const {
    return info_.id;
}

const std::string& BookCopy::title() const {
    return info_.title;
}

const std::string& BookCopy::author() const {
    return info_.author;
}

int BookCopy::year() const {
    return info_.year;
}

int BookCopy::branchId() const {
    return info_.branchId;
}

const BookInfo& BookCopy::info() const {
    return info_;
}

void BookCopy::setInfo(const BookInfo& info) {
    if (info.title.empty() || info.author.empty()) {
        throw std::invalid_argument("название и автор не должны быть пустыми");
    }
    info_ = info;
}
