cmake_minimum_required(VERSION 3.10)
project(lab07_coroutines)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(src)

add_executable(lab07
        src/main.cpp
        src/npc.cpp
        src/game.cpp
)

find_package(GTest REQUIRED)

add_executable(lab07_tests
        tests/test_lab07.cpp
        src/npc.cpp
        src/factory.h
        src/observer.h
)

target_link_libraries(lab07_tests
        GTest::gtest
        GTest::gtest_main
        pthread
)

enable_testing()
add_test(NAME lab07_tests COMMAND lab07_tests)