#include <gtest/gtest.h>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>
#include "pentagon.h"
#include "polygon_collection.h"
#include "square.h"
#include "triangle.h"

const double PI = std::acos(-1.0);

Pentagon regular_pentagon() {
    Point p[5];
    for (int i = 0; i < 5; i++) {
        double angle = 2.0 * PI * i / 5.0;
        p[i] = Point{std::cos(angle), std::sin(angle)};
    }
    return Pentagon(p[0], p[1], p[2], p[3], p[4]);
}

TEST(Metric, TriangleFromExample) {
    Triangle t(Point{0, 0}, Point{4, 0}, Point{2, 3});
    EXPECT_NEAR(t.metric(), 6.0, 1e-9);
}

TEST(Metric, Square) {
    Square s(Point{0, 0}, Point{3, 0}, Point{3, 3}, Point{0, 3});
    EXPECT_NEAR(s.metric(), 9.0, 1e-9);
}

TEST(Metric, PentagonAnyOrientation) {
    Pentagon p(Point{0, 0}, Point{2, 0}, Point{3, 2}, Point{1, 3}, Point{-1, 2});
    EXPECT_NEAR(p.metric(), 8.0, 1e-9);
    Pentagon back(Point{-1, 2}, Point{1, 3}, Point{3, 2}, Point{2, 0}, Point{0, 0});
    EXPECT_NEAR(back.metric(), 8.0, 1e-9);
}

TEST(Center, Triangle) {
    Triangle t(Point{0, 0}, Point{4, 0}, Point{2, 3});
    Point c = t.center();
    EXPECT_NEAR(c.x, 2.0, 1e-9);
    EXPECT_NEAR(c.y, 1.0, 1e-9);
}

TEST(Perimeter, AllThreeClasses) {
    Triangle t(Point{0, 0}, Point{3, 0}, Point{0, 4});
    EXPECT_NEAR(t.perimeter(), 12.0, 1e-9);
    Square s(Point{1, 1}, Point{3, 1}, Point{3, 3}, Point{1, 3});
    EXPECT_NEAR(s.perimeter(), 8.0, 1e-9);
    Pentagon p = regular_pentagon();
    EXPECT_NEAR(p.perimeter(), 5.0 * 2.0 * std::sin(PI / 5.0), 1e-9);
}

TEST(Perimeter, VirtualCallThroughBase) {
    Square s(Point{0, 0}, Point{0, 5}, Point{5, 5}, Point{5, 0});
    const Polygon& base = s;
    EXPECT_NEAR(base.perimeter(), 20.0, 1e-9);
}

TEST(TypeSpecific, IsEquilateral) {
    Triangle eq(Point{0, 0}, Point{2, 0}, Point{1, std::sqrt(3.0)});
    EXPECT_TRUE(eq.isEquilateral());
    Triangle other(Point{0, 0}, Point{4, 0}, Point{2, 3});
    EXPECT_FALSE(other.isEquilateral());
}

TEST(TypeSpecific, SquareSide) {
    Square rotated(Point{0, 0}, Point{1, 1}, Point{0, 2}, Point{-1, 1});
    EXPECT_NEAR(rotated.side(), std::sqrt(2.0), 1e-9);
    EXPECT_NEAR(rotated.metric(), 2.0, 1e-9);
}

TEST(TypeSpecific, IsRegular) {
    EXPECT_TRUE(regular_pentagon().isRegular());
    EXPECT_FALSE(Pentagon().isRegular());
}

TEST(DynamicCast, RightAndWrongType) {
    Polygon* polygon = new Square();
    EXPECT_NE(dynamic_cast<Square*>(polygon), nullptr);
    EXPECT_EQ(dynamic_cast<Triangle*>(polygon), nullptr);
    EXPECT_EQ(dynamic_cast<Pentagon*>(polygon), nullptr);
    delete polygon;
}

TEST(Collection, TotalMetric) {
    PolygonCollection c;
    c.add(new Triangle(Point{0, 0}, Point{4, 0}, Point{2, 3}));
    c.add(new Square(Point{0, 0}, Point{2, 0}, Point{2, 2}, Point{0, 2}));
    c.add(new Pentagon());
    EXPECT_EQ(c.size(), 3u);
    EXPECT_NEAR(c.totalMetric(), 6.0 + 4.0 + 8.0, 1e-9);
}

TEST(Collection, EmptyAndRemove) {
    PolygonCollection c;
    EXPECT_TRUE(c.empty());
    EXPECT_NEAR(c.totalMetric(), 0.0, 1e-12);
    EXPECT_FALSE(c.remove(0));
    c.add(new Triangle());
    c.add(new Square());
    EXPECT_TRUE(c.remove(0));
    EXPECT_EQ(c.size(), 1u);
    EXPECT_STREQ(c[0].name(), "Square");
    EXPECT_THROW(c[5], std::out_of_range);
}

TEST(Collection, CopyIsDeepAndMoveEmptiesSource) {
    PolygonCollection a;
    a.add(new Square(Point{0, 0}, Point{3, 0}, Point{3, 3}, Point{0, 3}));
    PolygonCollection b(a);
    EXPECT_NE(&a[0], &b[0]);
    EXPECT_NE(dynamic_cast<const Square*>(&b[0]), nullptr);
    a.clear();
    EXPECT_NEAR(b.totalMetric(), 9.0, 1e-9);

    PolygonCollection c(std::move(b));
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(c.size(), 1u);

    PolygonCollection d;
    d = c;
    d = std::move(c);
    EXPECT_TRUE(c.empty());
    EXPECT_EQ(d.size(), 1u);
}

TEST(Stream, OutputHasNameAndFields) {
    Triangle t(Point{0, 0}, Point{4, 0}, Point{2, 3});
    std::ostringstream out;
    out << t;
    EXPECT_EQ(out.str(), "Triangle: (0, 0) (4, 0) (2, 3) center=(2, 1) area=6 perimeter=11.2111");
}

TEST(Stream, InputGivesExpectedMetric) {
    std::istringstream in("0 0 5 0 5 5 0 5");
    Square s;
    in >> s;
    EXPECT_TRUE(static_cast<bool>(in));
    EXPECT_NEAR(s.metric(), 25.0, 1e-9);
    EXPECT_NEAR(s.side(), 5.0, 1e-9);
}

TEST(Stream, BadInputSetsFailbit) {
    std::istringstream not_square("0 0 4 0 4 1 0 1");
    Square s;
    not_square >> s;
    EXPECT_TRUE(not_square.fail());
    EXPECT_NEAR(s.metric(), 1.0, 1e-9);

    std::istringstream degenerate("0 0 1 1 2 2");
    Triangle t;
    degenerate >> t;
    EXPECT_TRUE(degenerate.fail());
}

TEST(Operators, EqualityByMetric) {
    Triangle t(Point{0, 0}, Point{4, 0}, Point{0, 2});
    Square s(Point{0, 0}, Point{2, 0}, Point{2, 2}, Point{0, 2});
    EXPECT_TRUE(t == s);
    EXPECT_FALSE(t != s);
    Square big(Point{0, 0}, Point{3, 0}, Point{3, 3}, Point{0, 3});
    EXPECT_TRUE(s != big);
}

TEST(Operators, CastToDouble) {
    Square s(Point{0, 0}, Point{3, 0}, Point{3, 3}, Point{0, 3});
    EXPECT_NEAR(static_cast<double>(s), s.metric(), 1e-12);
}

TEST(EdgeCases, DegenerateConstructorsThrow) {
    EXPECT_THROW(Triangle(Point{0, 0}, Point{1, 1}, Point{2, 2}), std::invalid_argument);
    EXPECT_THROW(Square(Point{0, 0}, Point{0, 0}, Point{0, 0}, Point{0, 0}), std::invalid_argument);
    EXPECT_THROW(Square(Point{0, 0}, Point{4, 0}, Point{4, 1}, Point{0, 1}), std::invalid_argument);
    EXPECT_THROW(Pentagon(Point{0, 0}, Point{1, 0}, Point{2, 0}, Point{3, 0}, Point{4, 0}),
                 std::invalid_argument);
}

TEST(EdgeCases, DeleteThroughBasePointer) {
    Polygon* items[3] = {new Triangle(), new Square(), new Pentagon()};
    for (Polygon* p : items) {
        delete p;
    }
    SUCCEED();
}
