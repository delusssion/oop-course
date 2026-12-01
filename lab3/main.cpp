#include <iostream>
#include "geo_set.h"

int main() {
    GeoCoordinateSet a;
    a.add(GeoCoordinate(55.75, 37.62));
    a.add(GeoCoordinate(59.94, 30.31));
    a.add(GeoCoordinate(-33.87, 151.21));
    a += GeoCoordinate(55.75, 30.0);

    std::cout << "A = " << a << std::endl;
    std::cout << "add (100, 0): " << a.add(GeoCoordinate(100.0, 0.0)) << std::endl;
    std::cout << "add (55.75, 37.62) again: " << a.add(GeoCoordinate(55.75, 37.62)) << std::endl;

    GeoCoordinateSet b;
    b += GeoCoordinate(55.75, 37.62);
    b += GeoCoordinate(40.71, -74.01);
    b += GeoCoordinate(-33.87, 151.21);
    std::cout << "B = " << b << std::endl;

    std::cout << "A | B = " << (a | b) << std::endl;
    std::cout << "A & B = " << (a & b) << std::endl;
    std::cout << "A - B = " << (a - b) << std::endl;
    std::cout << "A contains (59.94, 30.31): " << a(GeoCoordinate(59.94, 30.31)) << std::endl;
    std::cout << "(A & B) <= A: " << ((a & b) <= a) << std::endl;
    std::cout << "B <= A: " << (b <= a) << std::endl;

    a -= GeoCoordinate(59.94, 30.31);
    std::cout << "A after remove = " << a << std::endl;
    std::cout << "A == B: " << (a == b) << std::endl;

    std::cout << "Введите координаты (широта долгота), любая буква для конца:" << std::endl;
    GeoCoordinateSet input;
    double lat = 0.0;
    double lon = 0.0;
    while (std::cin >> lat >> lon) {
        if (!input.add(GeoCoordinate(lat, lon))) {
            std::cout << "не добавлена (некорректная или повтор)" << std::endl;
        }
    }
    std::cout << "Итог: " << input << std::endl;
    return 0;
}
