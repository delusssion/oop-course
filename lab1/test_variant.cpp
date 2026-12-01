#include <gtest/gtest.h>
#include "array_ops.h"

TEST(ArrayOps, CreateAndDelete) {
    int* arr = array_create(5);
    ASSERT_NE(arr, nullptr);
    for (std::size_t i = 0; i < 5; i++) {
        EXPECT_EQ(arr[i], 0);
    }
    array_delete(arr);
    EXPECT_EQ(arr, nullptr);
}

TEST(ArrayOps, CreateEmpty) {
    int* arr = array_create(0);
    EXPECT_EQ(arr, nullptr);
    array_delete(arr);
}

TEST(ArrayOps, InsertMiddle) {
    std::size_t size = 3;
    int* arr = array_create(size);
    arr[0] = 1;
    arr[1] = 2;
    arr[2] = 3;
    arr = array_insert(arr, size, 1, 10);
    ASSERT_EQ(size, 4u);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 10);
    EXPECT_EQ(arr[2], 2);
    EXPECT_EQ(arr[3], 3);
    array_delete(arr);
}

TEST(ArrayOps, InsertIntoEmpty) {
    std::size_t size = 0;
    int* arr = nullptr;
    arr = array_insert(arr, size, 0, 7);
    ASSERT_EQ(size, 1u);
    EXPECT_EQ(arr[0], 7);
    array_delete(arr);
}

TEST(ArrayOps, Remove) {
    std::size_t size = 3;
    int* arr = array_create(size);
    arr[0] = 1;
    arr[1] = 2;
    arr[2] = 3;
    arr = array_remove(arr, size, 0);
    ASSERT_EQ(size, 2u);
    EXPECT_EQ(arr[0], 2);
    EXPECT_EQ(arr[1], 3);
    arr = array_remove(arr, size, 5);
    EXPECT_EQ(size, 2u);
    array_delete(arr);
}

TEST(ArrayOps, Resize) {
    std::size_t size = 2;
    int* arr = array_create(size);
    arr[0] = 4;
    arr[1] = 5;
    arr = array_resize(arr, size, 4);
    size = 4;
    EXPECT_EQ(arr[0], 4);
    EXPECT_EQ(arr[1], 5);
    EXPECT_EQ(arr[2], 0);
    arr = array_resize(arr, size, 1);
    size = 1;
    EXPECT_EQ(arr[0], 4);
    array_delete(arr);
}

TEST(IsSorted, Works) {
    int sorted[] = {1, 2, 2, 5};
    int unsorted[] = {3, 1, 2};
    EXPECT_TRUE(array_is_sorted(sorted, 4));
    EXPECT_FALSE(array_is_sorted(unsorted, 3));
    EXPECT_TRUE(array_is_sorted(nullptr, 0));
}

TEST(BinarySearch, Found) {
    int arr[] = {1, 3, 5, 7, 9};
    std::size_t index = 100;
    EXPECT_TRUE(array_binary_search(arr, 5, 7, index));
    EXPECT_EQ(index, 3u);
    EXPECT_TRUE(array_binary_search(arr, 5, 1, index));
    EXPECT_EQ(index, 0u);
}

TEST(BinarySearch, NotFoundAndEmpty) {
    int arr[] = {1, 3, 5};
    std::size_t index = 100;
    EXPECT_FALSE(array_binary_search(arr, 3, 4, index));
    EXPECT_FALSE(array_binary_search(arr, 3, 0, index));
    EXPECT_FALSE(array_binary_search(nullptr, 0, 1, index));
    EXPECT_EQ(index, 100u);
}

TEST(Merge, ExampleFromTask) {
    int a[] = {1, 3, 5};
    int b[] = {2, 4, 6};
    std::size_t out_size = 0;
    int* result = array_merge(a, 3, b, 3, out_size);
    ASSERT_EQ(out_size, 6u);
    for (std::size_t i = 0; i < 6; i++) {
        EXPECT_EQ(result[i], static_cast<int>(i + 1));
    }
    array_delete(result);
}

TEST(Merge, WithDuplicatesAndDifferentSizes) {
    int a[] = {1, 2, 2, 9};
    int b[] = {2, 3};
    std::size_t out_size = 0;
    int* result = array_merge(a, 4, b, 2, out_size);
    int expected[] = {1, 2, 2, 2, 3, 9};
    ASSERT_EQ(out_size, 6u);
    for (std::size_t i = 0; i < 6; i++) {
        EXPECT_EQ(result[i], expected[i]);
    }
    array_delete(result);
}

TEST(Merge, OneArrayEmpty) {
    int a[] = {4, 7};
    std::size_t out_size = 0;
    int* result = array_merge(a, 2, nullptr, 0, out_size);
    ASSERT_EQ(out_size, 2u);
    EXPECT_EQ(result[0], 4);
    EXPECT_EQ(result[1], 7);
    array_delete(result);

    result = array_merge(nullptr, 0, a, 2, out_size);
    ASSERT_EQ(out_size, 2u);
    EXPECT_EQ(result[0], 4);
    EXPECT_EQ(result[1], 7);
    array_delete(result);
}

TEST(Merge, BothEmpty) {
    std::size_t out_size = 10;
    int* result = array_merge(nullptr, 0, nullptr, 0, out_size);
    EXPECT_EQ(out_size, 0u);
    EXPECT_EQ(result, nullptr);
}

TEST(Variant, MergedArrayIsSortedAndSearchable) {
    int a[] = {-5, 0, 10};
    int b[] = {-7, 3, 3, 20};
    std::size_t out_size = 0;
    int* result = array_merge(a, 3, b, 4, out_size);
    EXPECT_EQ(out_size, 7u);
    EXPECT_TRUE(array_is_sorted(result, out_size));
    std::size_t index = 0;
    EXPECT_TRUE(array_binary_search(result, out_size, 10, index));
    EXPECT_EQ(index, 5u);
    EXPECT_FALSE(array_binary_search(result, out_size, 4, index));
    array_delete(result);
}
