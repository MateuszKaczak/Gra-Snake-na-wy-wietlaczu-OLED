cmake_minimum_required(VERSION 3.20)

project(SnakeTests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)

add_executable(MenuLogicTests
    MenuLogic.cpp
    tests/MenuLogicTest.cpp
)

target_link_libraries(MenuLogicTests
    GTest::gtest_main
)

enable_testing()

include(GoogleTest)
gtest_discover_tests(MenuLogicTests)