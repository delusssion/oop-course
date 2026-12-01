#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include <utility>
#include "geo_set.h"

std::string to_string(const GeoCoordinateSet& s) {
    std::ostringstream out;
    out << s;
    return out.str();
}

TEST(GeoCoordinateTest, Validation) {
    EXPECT_TRUE(GeoCoordinate(55.75, 37.62).is_valid());
    EXPECT_TRUE(GeoCoordinate(90.0, 180.0).is_valid());
    EXPECT_TRUE(GeoCoordinate(-90.0, -180.0).is_valid());
    EXPECT_FALSE(GeoCoordinate(90.5, 0.0).is_valid());
    EXPECT_FALSE(GeoCoordinate(0.0, -180.1).is_valid());
}

TEST(GeoCoordinateTest, CompareAndPrint) {
    GeoCoordinate a(10.0, 5.0);
    GeoCoordinate b(10.0, 7.0);
    GeoCoordinate c(-3.0, 100.0);
    EXPECT_TRUE(a < b);
    EXPECT_TRUE(c < a);
    EXPECT_FALSE(a < a);
    EXPECT_TRUE(a == GeoCoordinate(10.0, 5.0));
    EXPECT_TRUE(a != b);
    std::ostringstream out;
    out << GeoCoordinate(55.75, -37.5);
    EXPECT_EQ(out.str(), "(55.75, -37.5)");
}

TEST(GeoSetTest, EmptySet) {
    GeoCoordinateSet s;
    EXPECT_EQ(s.size(), 0u);
    EXPECT_TRUE(s.empty());
    EXPECT_FALSE(s.contains(GeoCoordinate(0.0, 0.0)));
}

TEST(GeoSetTest, AddNewAndDuplicate) {
    GeoCoordinateSet s;
    EXPECT_TRUE(s.add(GeoCoordinate(1.0, 2.0)));
    EXPECT_FALSE(s.add(GeoCoordinate(1.0, 2.0)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(GeoSetTest, AddInvalidCoordinate) {
    GeoCoordinateSet s;
    EXPECT_FALSE(s.add(GeoCoordinate(91.0, 0.0)));
    EXPECT_FALSE(s.add(GeoCoordinate(0.0, 200.0)));
    EXPECT_TRUE(s.empty());
}

TEST(GeoSetTest, KeepsSortedOrder) {
    GeoCoordinateSet s;
    s.add(GeoCoordinate(50.0, 10.0));
    s.add(GeoCoordinate(-20.0, 0.0));
    s.add(GeoCoordinate(50.0, -5.0));
    s.add(GeoCoordinate(0.0, 0.0));
    EXPECT_EQ(to_string(s), "{ (-20, 0), (0, 0), (50, -5), (50, 10) }");
}

TEST(GeoSetTest, Remove) {
    GeoCoordinateSet s;
    s += GeoCoordinate(1.0, 1.0);
    s += GeoCoordinate(2.0, 2.0);
    s += GeoCoordinate(3.0, 3.0);
    EXPECT_TRUE(s.remove(GeoCoordinate(2.0, 2.0)));
    EXPECT_FALSE(s.remove(GeoCoordinate(2.0, 2.0)));
    EXPECT_FALSE(s.remove(GeoCoordinate(7.0, 7.0)));
    EXPECT_EQ(s.size(), 2u);
    EXPECT_EQ(to_string(s), "{ (1, 1), (3, 3) }");
    EXPECT_TRUE(s.remove(GeoCoordinate(3.0, 3.0)));
    EXPECT_TRUE(s.remove(GeoCoordinate(1.0, 1.0)));
    EXPECT_TRUE(s.empty());
}

TEST(GeoSetTest, ContainsAndCallOperatorAgree) {
    GeoCoordinateSet s;
    s += GeoCoordinate(55.75, 37.62);
    GeoCoordinate in(55.75, 37.62);
    GeoCoordinate out(55.75, 37.63);
    EXPECT_EQ(s.contains(in), s(in));
    EXPECT_EQ(s.contains(out), s(out));
    EXPECT_TRUE(s(in));
    EXPECT_FALSE(s(out));
}

TEST(GeoSetTest, CopyIsIndependent) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    GeoCoordinateSet b(a);
    b += GeoCoordinate(2.0, 2.0);
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(b.size(), 2u);

    GeoCoordinateSet c;
    c = a;
    c -= GeoCoordinate(1.0, 1.0);
    EXPECT_TRUE(a.contains(GeoCoordinate(1.0, 1.0)));
    EXPECT_TRUE(c.empty());
}

TEST(GeoSetTest, SelfAssignment) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    a += GeoCoordinate(2.0, 2.0);
    GeoCoordinateSet& ref = a;
    a = ref;
    EXPECT_EQ(a.size(), 2u);
    a = std::move(ref);
    EXPECT_EQ(a.size(), 2u);
}

TEST(GeoSetTest, MoveLeavesSourceEmpty) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    GeoCoordinateSet b(std::move(a));
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(a.size(), 0u);
    EXPECT_TRUE(a.add(GeoCoordinate(5.0, 5.0)));

    GeoCoordinateSet c;
    c = std::move(b);
    EXPECT_EQ(c.size(), 1u);
    EXPECT_TRUE(b.empty());
}

TEST(GeoSetTest, SetOperations) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    a += GeoCoordinate(2.0, 2.0);
    a += GeoCoordinate(3.0, 3.0);
    GeoCoordinateSet b;
    b += GeoCoordinate(2.0, 2.0);
    b += GeoCoordinate(3.0, 3.0);
    b += GeoCoordinate(4.0, 4.0);

    EXPECT_EQ(to_string(a | b), "{ (1, 1), (2, 2), (3, 3), (4, 4) }");
    EXPECT_EQ(to_string(a & b), "{ (2, 2), (3, 3) }");
    EXPECT_EQ(to_string(a - b), "{ (1, 1) }");
    EXPECT_EQ(to_string(b - a), "{ (4, 4) }");
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(b.size(), 3u);
}

TEST(GeoSetTest, OperationsWithEmpty) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    GeoCoordinateSet empty;
    EXPECT_EQ(a | empty, a);
    EXPECT_TRUE((a & empty).empty());
    EXPECT_EQ(a - empty, a);
    EXPECT_TRUE((empty - a).empty());
}

TEST(GeoSetTest, EqualityIgnoresInsertOrder) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    a += GeoCoordinate(2.0, 2.0);
    GeoCoordinateSet b;
    b += GeoCoordinate(2.0, 2.0);
    b += GeoCoordinate(1.0, 1.0);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    b += GeoCoordinate(3.0, 3.0);
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(GeoSetTest, Subset) {
    GeoCoordinateSet a;
    a += GeoCoordinate(1.0, 1.0);
    a += GeoCoordinate(3.0, 3.0);
    GeoCoordinateSet b;
    b += GeoCoordinate(1.0, 1.0);
    b += GeoCoordinate(2.0, 2.0);
    b += GeoCoordinate(3.0, 3.0);
    EXPECT_TRUE(a <= b);
    EXPECT_FALSE(b <= a);
    EXPECT_TRUE(a <= a);
    EXPECT_TRUE(GeoCoordinateSet() <= a);
    EXPECT_FALSE(a <= GeoCoordinateSet());
    a += GeoCoordinate(4.0, 4.0);
    EXPECT_FALSE(a <= b);
}

TEST(GeoSetTest, OutputFormat) {
    GeoCoordinateSet s;
    EXPECT_EQ(to_string(s), "{ }");
    s += GeoCoordinate(55.75, 37.62);
    EXPECT_EQ(to_string(s), "{ (55.75, 37.62) }");
}

TEST(GeoSetTest, ChainedOperators) {
    GeoCoordinateSet s;
    (s += GeoCoordinate(1.0, 1.0)) += GeoCoordinate(2.0, 2.0);
    s -= GeoCoordinate(1.0, 1.0);
    EXPECT_EQ(s.size(), 1u);
}

TEST(GeoSetTest, Stress) {
    GeoCoordinateSet s;
    for (int i = 0; i < 1000; i++) {
        s.add(GeoCoordinate((i * 37) % 1000 * 0.1 - 50.0, i % 7));
    }
    for (int i = 0; i < 1000; i++) {
        s.add(GeoCoordinate((i * 37) % 1000 * 0.1 - 50.0, i % 7));
    }
    EXPECT_EQ(s.size(), 1000u);
    GeoCoordinateSet copy(s);
    EXPECT_EQ(copy, s);
    EXPECT_TRUE(s <= copy);
}
