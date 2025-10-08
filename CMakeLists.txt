cmake_minimum_required(VERSION 3.12)
project(oop_02)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(oop_02_main
    src/Six.cpp
    main.cpp
)

target_include_directories(oop_02_main PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

enable_testing()
find_package(GTest REQUIRED)

add_executable(oop_02_test
    src/Six.cpp
    test/test_six.cpp
)

target_include_directories(oop_02_test PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(oop_02_test GTest::gtest GTest::gtest_main)

add_test(NAME OOP02Test COMMAND oop_02_test)