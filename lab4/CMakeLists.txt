cmake_minimum_required(VERSION 3.20)
project(lab4 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

option(USE_SANITIZERS "Build with address and undefined sanitizers" OFF)
if(USE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -g)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(polygons
    polygon.cpp
    triangle.cpp
    square.cpp
    pentagon.cpp
    polygon_collection.cpp
)

add_executable(lab4 main.cpp)
target_link_libraries(lab4 polygons)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab4_tests tests.cpp)
target_link_libraries(lab4_tests polygons GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab4_tests)
