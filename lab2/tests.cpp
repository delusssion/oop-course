#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "matrix.h"

Matrix make_2x2(double a, double b, double c, double d) {
    Matrix m(2, 2);
    m.set(0, 0, a);
    m.set(0, 1, b);
    m.set(1, 0, c);
    m.set(1, 1, d);
    return m;
}

TEST(MatrixBasic, DefaultIsEmpty) {
    Matrix m;
    EXPECT_TRUE(m.empty());
    EXPECT_EQ(m.rows(), 0u);
    EXPECT_EQ(m.cols(), 0u);
}

TEST(MatrixBasic, ConstructorFillsValue) {
    Matrix m(2, 3, 7.5);
    EXPECT_EQ(m.rows(), 2u);
    EXPECT_EQ(m.cols(), 3u);
    for (std::size_t r = 0; r < 2; r++) {
        for (std::size_t c = 0; c < 3; c++) {
            EXPECT_DOUBLE_EQ(m.get(r, c), 7.5);
        }
    }
}

TEST(MatrixBasic, ZeroSizeGivesEmpty) {
    Matrix m(0, 5);
    EXPECT_TRUE(m.empty());
    EXPECT_EQ(m.cols(), 0u);
}

TEST(MatrixBasic, SetAndGet) {
    Matrix m(2, 2);
    m.set(1, 0, 3.0);
    EXPECT_DOUBLE_EQ(m.get(1, 0), 3.0);
    EXPECT_DOUBLE_EQ(m.get(0, 1), 0.0);
}

TEST(MatrixBasic, OutOfRangeThrows) {
    Matrix m(2, 2);
    EXPECT_THROW(m.get(2, 0), std::out_of_range);
    EXPECT_THROW(m.set(0, 2, 1.0), std::out_of_range);
}

TEST(MatrixRuleOfFive, CopyIsDeep) {
    Matrix a(2, 2, 1.0);
    Matrix b(a);
    b.set(0, 0, 9.0);
    EXPECT_DOUBLE_EQ(a.get(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(b.get(0, 0), 9.0);
}

TEST(MatrixRuleOfFive, MoveLeavesSourceEmpty) {
    Matrix a(2, 2, 4.0);
    Matrix b(std::move(a));
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(b.rows(), 2u);
    EXPECT_DOUBLE_EQ(b.get(1, 1), 4.0);
}

TEST(MatrixRuleOfFive, CopyAssignment) {
    Matrix a(1, 2, 3.0);
    Matrix b(3, 3, 0.0);
    b = a;
    EXPECT_EQ(b.rows(), 1u);
    EXPECT_EQ(b.cols(), 2u);
    b.set(0, 0, 8.0);
    EXPECT_DOUBLE_EQ(a.get(0, 0), 3.0);
}

TEST(MatrixRuleOfFive, MoveAssignment) {
    Matrix a(2, 2, 5.0);
    Matrix b;
    b = std::move(a);
    EXPECT_TRUE(a.empty());
    EXPECT_DOUBLE_EQ(b.get(0, 1), 5.0);
}

TEST(MatrixRuleOfFive, SelfAssignment) {
    Matrix a = make_2x2(1, 2, 3, 4);
    Matrix& ref = a;
    a = ref;
    EXPECT_EQ(a.rows(), 2u);
    EXPECT_DOUBLE_EQ(a.get(1, 1), 4.0);
}

TEST(MatrixOps, AddFromExample) {
    Matrix s(2, 2, 1.0);
    s.add(Matrix(2, 2, 2.0));
    EXPECT_DOUBLE_EQ(s.get(0, 0), 3.0);
    EXPECT_DOUBLE_EQ(s.get(1, 1), 3.0);
}

TEST(MatrixOps, AddWrongSizeThrows) {
    Matrix a(2, 2);
    EXPECT_THROW(a.add(Matrix(2, 3)), std::invalid_argument);
}

TEST(MatrixOps, MulFromExample) {
    Matrix m(2, 2, 1.0);
    m.mul(Matrix(2, 2, 2.0));
    EXPECT_DOUBLE_EQ(m.get(0, 0), 4.0);
    EXPECT_DOUBLE_EQ(m.get(1, 0), 4.0);
}

TEST(MatrixOps, MulRectangular) {
    Matrix a(2, 3, 1.0);
    Matrix b(3, 1, 2.0);
    a.mul(b);
    EXPECT_EQ(a.rows(), 2u);
    EXPECT_EQ(a.cols(), 1u);
    EXPECT_DOUBLE_EQ(a.get(1, 0), 6.0);
    EXPECT_THROW(b.mul(Matrix(2, 2)), std::invalid_argument);
}

TEST(MatrixOps, MulBySelf) {
    Matrix a = make_2x2(1, 2, 3, 4);
    a.mul(a);
    EXPECT_DOUBLE_EQ(a.get(0, 0), 7.0);
    EXPECT_DOUBLE_EQ(a.get(0, 1), 10.0);
    EXPECT_DOUBLE_EQ(a.get(1, 0), 15.0);
    EXPECT_DOUBLE_EQ(a.get(1, 1), 22.0);
}

TEST(MatrixOps, Print) {
    Matrix a = make_2x2(1, 2, 3, 4);
    std::ostringstream out;
    a.print(out);
    EXPECT_EQ(out.str(), "[1, 2]\n[3, 4]\n");
}

TEST(MatrixTrace, ExampleFromTask) {
    Matrix a = make_2x2(1, 2, 3, 4);
    EXPECT_DOUBLE_EQ(a.trace(), 5.0);
}

TEST(MatrixTrace, BiggerAndSingle) {
    Matrix a(3, 3, 2.0);
    a.set(1, 1, -1.5);
    EXPECT_DOUBLE_EQ(a.trace(), 2.5);
    EXPECT_DOUBLE_EQ(Matrix(1, 1, 7.0).trace(), 7.0);
}

TEST(MatrixTrace, EmptyIsZero) {
    Matrix a;
    EXPECT_DOUBLE_EQ(a.trace(), 0.0);
}

TEST(MatrixTrace, NotSquareThrows) {
    Matrix a(2, 3, 1.0);
    EXPECT_THROW(a.trace(), std::invalid_argument);
}
