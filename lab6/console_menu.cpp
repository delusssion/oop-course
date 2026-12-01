#include "console_menu.h"
#include <sstream>
#include <stdexcept>

ConsoleMenu::ConsoleMenu(LibraryCommands& commands, const LibraryQueries& queries,
                         const CopyKindRegistry& copyKinds, const CriterionRegistry& criteria,
                         std::istream& in, std::ostream& out)
    : commands_(commands), queries_(queries), copyKinds_(copyKinds), criteria_(criteria), in_(in), out_(out) {
}

void ConsoleMenu::run() {
    while (true) {
        printMenu();
        int choice = 0;
        try {
            choice = readInt("> ");
        } catch (const std::exception& e) {
            if (!in_) {
                return;
            }
            out_ << "Ошибка: " << e.what() << std::endl;
            continue;
        }
        if (choice == 0) {
            return;
        }
        try {
            if (!handle(choice)) {
                out_ << "Нет такого пункта" << std::endl;
            }
        } catch (const std::exception& e) {
            if (!in_) {
                return;
            }
            out_ << "Ошибка: " << e.what() << std::endl;
        }
    }
}

void ConsoleMenu::printMenu() const {
    out_ << std::endl;
    out_ << " 1. Показать филиалы          2. Добавить филиал" << std::endl;
    out_ << " 3. Показать копии книг       4. Добавить копию книги" << std::endl;
    out_ << " 5. Найти копию по id         6. Изменить копию" << std::endl;
    out_ << " 7. Удалить копию             8. Выдать копию" << std::endl;
    out_ << " 9. Вернуть выдачу           10. Показать выдачи" << std::endl;
    out_ << "11. Поиск по критерию        12. Посчитать по критерию" << std::endl;
    out_ << "13. Сумма и среднее сроков   14. Топ-N новых книг" << std::endl;
    out_ << "15. Удалить по критерию       0. Выход" << std::endl;
}

bool ConsoleMenu::handle(int choice) {
    switch (choice) {
        case 1: showBranches(); return true;
        case 2: addBranch(); return true;
        case 3: showCopies(); return true;
        case 4: addCopy(); return true;
        case 5: findCopy(); return true;
        case 6: updateCopy(); return true;
        case 7: removeCopy(); return true;
        case 8: lend(); return true;
        case 9: returnLoan(); return true;
        case 10: showLoans(); return true;
        case 11: search(); return true;
        case 12: countByCriterion(); return true;
        case 13: loanStatistics(); return true;
        case 14: topNewest(); return true;
        case 15: removeByCriterion(); return true;
        default: return false;
    }
}

void ConsoleMenu::showBranches() {
    for (const Branch& branch : queries_.allBranches()) {
        out_ << branch.id << ". " << branch.name << " (" << branch.address << ")" << std::endl;
    }
}

void ConsoleMenu::addBranch() {
    int id = readInt("Номер филиала: ");
    std::string name = readLine("Название: ");
    std::string address = readLine("Адрес: ");
    commands_.addBranch(Branch{id, name, address});
    out_ << "Филиал добавлен" << std::endl;
}

void ConsoleMenu::showCopies() {
    std::vector<const BookCopy*> copies = queries_.allCopies();
    if (copies.empty()) {
        out_ << "Копий нет" << std::endl;
    }
    for (const BookCopy* copy : copies) {
        printCopy(*copy);
    }
}

void ConsoleMenu::addCopy() {
    const std::vector<CopyKind>& kinds = copyKinds_.kinds();
    for (std::size_t i = 0; i < kinds.size(); i++) {
        out_ << i + 1 << ". " << kinds[i].name << std::endl;
    }
    int kind = readInt("Вид копии: ");
    if (kind < 1 || kind > static_cast<int>(kinds.size())) {
        throw std::invalid_argument("нет такого вида");
    }
    int id = readInt("id копии: ");
    BookInfo info = readInfo(id);
    std::istringstream extra(readLine(kinds[kind - 1].prompt + ": "));
    commands_.addCopy(kinds[kind - 1].create(info, extra));
    out_ << "Копия добавлена" << std::endl;
}

void ConsoleMenu::findCopy() {
    const BookCopy* copy = queries_.findCopy(readInt("id копии: "));
    if (copy == nullptr) {
        out_ << "Не найдено" << std::endl;
        return;
    }
    printCopy(*copy);
}

void ConsoleMenu::updateCopy() {
    int id = readInt("id копии: ");
    if (queries_.findCopy(id) == nullptr) {
        throw std::invalid_argument("нет копии с таким id");
    }
    commands_.updateCopy(readInfo(id));
    out_ << "Копия изменена" << std::endl;
}

void ConsoleMenu::removeCopy() {
    commands_.removeCopy(readInt("id копии: "));
    out_ << "Копия удалена вместе с её выдачами" << std::endl;
}

void ConsoleMenu::lend() {
    int copyId = readInt("id копии: ");
    std::string reader = readLine("Читатель: ");
    int days = readInt("Срок (дней): ");
    commands_.lend(copyId, reader, days);
    out_ << "Копия выдана" << std::endl;
}

void ConsoleMenu::returnLoan() {
    commands_.returnLoan(readInt("Номер выдачи: "));
    out_ << "Выдача закрыта" << std::endl;
}

void ConsoleMenu::showLoans() {
    std::vector<Loan> loans = queries_.allLoans();
    if (loans.empty()) {
        out_ << "Выдач нет" << std::endl;
    }
    for (const Loan& loan : loans) {
        const BookCopy* copy = queries_.findCopy(loan.copyId);
        out_ << "#" << loan.id << " копия " << loan.copyId;
        if (copy != nullptr) {
            out_ << " «" << copy->title() << "»";
        }
        out_ << " — " << loan.reader << ", " << loan.days << " дн." << std::endl;
    }
}

void ConsoleMenu::search() {
    std::unique_ptr<CopyCriterion> criterion = chooseCriterion();
    std::vector<const BookCopy*> found = queries_.select(*criterion);
    out_ << "Найдено: " << found.size() << std::endl;
    for (const BookCopy* copy : found) {
        printCopy(*copy);
    }
}

void ConsoleMenu::countByCriterion() {
    std::unique_ptr<CopyCriterion> criterion = chooseCriterion();
    out_ << "Подходящих копий: " << queries_.count(*criterion) << std::endl;
}

void ConsoleMenu::loanStatistics() {
    out_ << "Выдач: " << queries_.allLoans().size() << std::endl;
    out_ << "Сумма сроков: " << queries_.totalLoanDays() << " дн." << std::endl;
    out_ << "Средний срок: " << queries_.averageLoanDays() << " дн." << std::endl;
}

void ConsoleMenu::topNewest() {
    int n = readInt("N: ");
    if (n < 0) {
        throw std::invalid_argument("N должно быть >= 0");
    }
    for (const BookCopy* copy : queries_.topNewest(static_cast<std::size_t>(n))) {
        printCopy(*copy);
    }
}

void ConsoleMenu::removeByCriterion() {
    std::unique_ptr<CopyCriterion> criterion = chooseCriterion();
    out_ << "Удалено копий: " << commands_.removeWhere(*criterion) << std::endl;
}

void ConsoleMenu::printCopy(const BookCopy& copy) const {
    const Branch* branch = queries_.findBranch(copy.branchId());
    out_ << "[" << copy.id() << "] «" << copy.title() << "», " << copy.author() << ", " << copy.year()
         << " — " << copy.kindName() << " (" << copy.details() << "), филиал: "
         << (branch != nullptr ? branch->name : "?") << ", выдана " << queries_.activeLoans(copy.id())
         << " из " << copy.maxActiveLoans() << ", срок до " << copy.maxLoanDays() << " дн." << std::endl;
}

BookInfo ConsoleMenu::readInfo(int id) {
    std::string title = readLine("Название: ");
    std::string author = readLine("Автор: ");
    int year = readInt("Год издания: ");
    int branchId = readInt("Номер филиала: ");
    return BookInfo{id, title, author, year, branchId};
}

std::unique_ptr<CopyCriterion> ConsoleMenu::chooseCriterion() {
    const std::vector<CriterionKind>& kinds = criteria_.kinds();
    for (std::size_t i = 0; i < kinds.size(); i++) {
        out_ << i + 1 << ". " << kinds[i].name << std::endl;
    }
    int kind = readInt("Критерий: ");
    if (kind < 1 || kind > static_cast<int>(kinds.size())) {
        throw std::invalid_argument("нет такого критерия");
    }
    return kinds[kind - 1].create(readLine(kinds[kind - 1].prompt + ": "));
}

std::string ConsoleMenu::readLine(const std::string& prompt) {
    out_ << prompt;
    std::string line;
    if (!std::getline(in_, line)) {
        throw std::runtime_error("ввод закончился");
    }
    return line;
}

int ConsoleMenu::readInt(const std::string& prompt) {
    std::string line = readLine(prompt);
    std::size_t used = 0;
    int value = 0;
    try {
        value = std::stoi(line, &used);
    } catch (const std::exception&) {
        throw std::invalid_argument("нужно целое число");
    }
    if (used != line.size()) {
        throw std::invalid_argument("нужно целое число");
    }
    return value;
}
