#include <iostream>
#include <stdexcept>
#include <utility>
#include "matrix.h"

int main() {
    Matrix a(2, 2, 1.0);
    Matrix b(2, 2, 2.0);

    Matrix s(a);
    s.add(b);
    std::cout << "a + b:" << std::endl;
    s.print(std::cout);

    Matrix m(a);
    m.mul(b);
    std::cout << "a * b:" << std::endl;
    m.print(std::cout);

    a.set(0, 0, 5.0);
    std::cout << "a после set(0, 0, 5):" << std::endl;
    a.print(std::cout);
    std::cout << a.rows() << "x" << a.cols() << std::endl;

    Matrix t(2, 2);
    t.set(0, 0, 1.0);
    t.set(0, 1, 2.0);
    t.set(1, 0, 3.0);
    t.set(1, 1, 4.0);
    std::cout << "t:" << std::endl;
    t.print(std::cout);
    std::cout << "trace(t) = " << t.trace() << std::endl;

    Matrix moved(std::move(t));
    std::cout << "После перемещения t пустая: " << t.empty()
              << ", trace(moved) = " << moved.trace() << std::endl;

    Matrix rect(2, 3, 1.0);
    try {
        rect.trace();
    } catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }
    return 0;
}
