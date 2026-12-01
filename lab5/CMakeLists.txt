cmake_minimum_required(VERSION 3.20)
project(lab5 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

option(USE_ASAN "Build with AddressSanitizer" ON)
if(USE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address)
endif()

add_library(event_tree
    event.cpp
    criterion.cpp
    selection.cpp
    event_tree.cpp
)

add_executable(lab5 main.cpp)
target_link_libraries(lab5 event_tree)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab5_tests tests.cpp)
target_link_libraries(lab5_tests event_tree GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab5_tests)
