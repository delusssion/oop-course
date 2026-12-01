#include <iostream>
#include <limits>
#include "pentagon.h"
#include "polygon_collection.h"
#include "square.h"
#include "triangle.h"

void show_details(const Polygon& polygon) {
    const Triangle* triangle = dynamic_cast<const Triangle*>(&polygon);
    if (triangle != nullptr) {
        std::cout << "   равносторонний: " << (triangle->isEquilateral() ? "да" : "нет") << std::endl;
    }
    const Square* square = dynamic_cast<const Square*>(&polygon);
    if (square != nullptr) {
        std::cout << "   сторона: " << square->side() << std::endl;
    }
    const Pentagon* pentagon = dynamic_cast<const Pentagon*>(&polygon);
    if (pentagon != nullptr) {
        std::cout << "   правильный: " << (pentagon->isRegular() ? "да" : "нет") << std::endl;
    }
}

void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    PolygonCollection polygons;
    polygons.add(new Triangle(Point{0, 0}, Point{4, 0}, Point{2, 3}));
    polygons.add(new Square(Point{0, 0}, Point{2, 0}, Point{2, 2}, Point{0, 2}));
    polygons.add(new Pentagon());

    while (true) {
        std::cout << std::endl;
        std::cout << "1. Добавить треугольник (3 пары x y)" << std::endl;
        std::cout << "2. Добавить квадрат (4 пары x y по порядку обхода)" << std::endl;
        std::cout << "3. Добавить пятиугольник (5 пар x y по порядку обхода)" << std::endl;
        std::cout << "4. Показать все фигуры" << std::endl;
        std::cout << "5. Суммарная площадь" << std::endl;
        std::cout << "6. Периметры фигур" << std::endl;
        std::cout << "7. Удалить фигуру по номеру" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "> ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            clear_input();
            std::cout << "Ошибка ввода" << std::endl;
            continue;
        }

        if (choice == 0) {
            break;
        } else if (choice >= 1 && choice <= 3) {
            Polygon* polygon = nullptr;
            if (choice == 1) {
                polygon = new Triangle();
            } else if (choice == 2) {
                polygon = new Square();
            } else {
                polygon = new Pentagon();
            }
            std::cout << "Введите координаты вершин: ";
            if (std::cin >> *polygon) {
                polygons.add(polygon);
                std::cout << "Добавлено: " << *polygon << std::endl;
            } else {
                delete polygon;
                clear_input();
                std::cout << "Некорректные данные (фигура вырождена или не подходит под свой тип)" << std::endl;
            }
        } else if (choice == 4) {
            if (polygons.empty()) {
                std::cout << "Коллекция пуста" << std::endl;
            }
            for (std::size_t i = 0; i < polygons.size(); i++) {
                std::cout << i << ") " << polygons[i] << std::endl;
                show_details(polygons[i]);
            }
        } else if (choice == 5) {
            std::cout << "Суммарная площадь = " << polygons.totalMetric() << std::endl;
        } else if (choice == 6) {
            for (std::size_t i = 0; i < polygons.size(); i++) {
                std::cout << i << ") " << polygons[i].name() << ": периметр = "
                          << polygons[i].perimeter() << std::endl;
            }
        } else if (choice == 7) {
            std::size_t index = 0;
            std::cout << "Номер: ";
            if (!(std::cin >> index)) {
                clear_input();
                std::cout << "Ошибка ввода" << std::endl;
            } else if (polygons.remove(index)) {
                std::cout << "Удалено" << std::endl;
            } else {
                std::cout << "Нет такого номера" << std::endl;
            }
        } else {
            std::cout << "Нет такого пункта" << std::endl;
        }
    }
    return 0;
}
