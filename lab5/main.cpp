#include <iostream>
#include "criterion.h"
#include "event_tree.h"

int main() {
    EventTree tree;
    tree.insert(Event("Конференция", Date{2024, 6, 20}));
    tree.insert(Event("Выставка", Date{2023, 11, 5}));
    tree.insert(Event("Олимпиада", Date{2024, 10, 1}));
    tree.insert(Event("Хакатон", Date{2024, 3, 15}));
    tree.insert(Event("Концерт", Date{2025, 2, 10}));
    tree.insert(Event("Фестиваль", Date{2024, 12, 31}));

    std::cout << "Дубликат даты 2024 3 15 добавлен: "
              << tree.insert(Event("Повтор", Date{2024, 3, 15})) << std::endl;

    std::cout << "Симметричный обход (" << tree.size() << " записей, высота "
              << tree.height() << "):" << std::endl;
    tree.inOrder().print(std::cout);

    DateRangeCriterion criterion(Date{2024, 1, 1}, Date{2025, 1, 1});
    Selection selection = tree.select(criterion);
    std::cout << std::endl << "Выборка по критерию «дата в [2024-01-01, 2025-01-01)»:" << std::endl;
    selection.print(std::cout);

    std::weak_ptr<Event> found = tree.find(Event(Date{2024, 10, 1}));
    std::shared_ptr<Event> locked = found.lock();
    if (locked) {
        std::cout << std::endl << "Найдено по дате 2024 10 1: " << *locked << std::endl;
    }
    locked.reset();

    tree.remove(Event(Date{2024, 6, 20}));
    std::cout << std::endl << "После удаления записи с датой 2024 6 20: в выборке "
              << selection.size() << " ссылки, из них " << selection.expiredCount()
              << " истёкшая" << std::endl;
    selection.print(std::cout);

    std::cout << std::endl << "Живых записей Event: " << Event::aliveCount() << std::endl;
    return 0;
}
