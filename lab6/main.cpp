#include <iostream>
#include "console_menu.h"
#include "criteria.h"
#include "electronic_copy.h"
#include "library_commands.h"
#include "library_data.h"
#include "library_queries.h"
#include "printed_copy.h"
#include "registries.h"

void addDemoData(LibraryCommands& commands) {
    commands.addBranch(Branch{1, "Центральный", "ул. Ленина, 1"});
    commands.addBranch(Branch{2, "Северный", "пр. Мира, 15"});
    commands.addBranch(Branch{3, "Онлайн", "library.example"});

    commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{1, "Война и мир", "Толстой", 1869, 1}, 1225));
    commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{2, "Анна Каренина", "Толстой", 1878, 2}, 864));
    commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{3, "Мастер и Маргарита", "Булгаков", 1967, 1}, 480));
    commands.addCopy(std::make_unique<ElectronicCopy>(BookInfo{4, "Война и мир", "Толстой", 1869, 3}, "EPUB", 3));
    commands.addCopy(std::make_unique<ElectronicCopy>(BookInfo{5, "Чистый код", "Мартин", 2008, 3}, "PDF", 5));
    commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{6, "Язык программирования C++", "Страуструп", 2013, 2}, 1376));

    commands.lend(1, "Иванов", 14);
    commands.lend(4, "Петров", 30);
    commands.lend(4, "Сидоров", 21);
    commands.lend(6, "Иванов", 7);
}

int main() {
    LibraryData data;
    LibraryCommands commands(data);
    LibraryQueries queries(data);

    CopyKindRegistry copyKinds;
    copyKinds.add("Печатная", "Число страниц", PrintedCopy::read);
    copyKinds.add("Электронная", "Формат и число лицензий (например: PDF 3)", ElectronicCopy::read);

    CriterionRegistry criteria;
    criteria.add("По филиалу", "Номер филиала", ByBranch::fromText);
    criteria.add("По автору", "Автор", ByAuthor::fromText);

    addDemoData(commands);

    ConsoleMenu menu(commands, queries, copyKinds, criteria, std::cin, std::cout);
    menu.run();
    return 0;
}
