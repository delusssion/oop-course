cmake_minimum_required(VERSION 3.20)
project(lab6 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

option(USE_SANITIZERS "Build with address and undefined sanitizers" OFF)
if(USE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -g)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(library
    book_copy.cpp
    printed_copy.cpp
    electronic_copy.cpp
    criteria.cpp
    library_commands.cpp
    library_queries.cpp
    registries.cpp
)

add_executable(lab6 main.cpp console_menu.cpp)
target_link_libraries(lab6 library)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab6_tests tests.cpp)
target_link_libraries(lab6_tests library GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab6_tests)
