# OOP course labs

| Лаба | Вариант | Тема | Папка |
|------|---------|------|-------|
| 1 | 8 | Основы C++: динамический массив, слияние двух отсортированных массивов | `lab1` |
| 2 | 15 | Класс `Matrix`, RAII и правило пяти, след матрицы `trace()` | `lab2` |
| 3 | 14 | Множество `GeoCoordinateSet`: sorted + бинарный поиск, подмножество `<=` | `lab3` |
| 4 | 8 | Полиморфизм: многоугольники `Triangle`, `Square`, `Pentagon`, `perimeter()` | `lab4` |
| 5 | 6 | Дерево поиска событий по дате, `unique_ptr` / `shared_ptr` / `weak_ptr` | `lab5` |
| 6 | 6 | SOLID и STL: библиотека-филиал, печатные и электронные копии книг | `lab6` |

Сборка любой лабы:

```
cd labN
cmake -S . -B build
cmake --build build
./build/labN
./build/labN_tests
```

Для лабы 1 тесты называются `lab1_tests`. Google Test скачивается CMake при первой сборке.
