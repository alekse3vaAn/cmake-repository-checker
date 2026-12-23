cmake_minimum_required(VERSION 3.16)
project(SEC3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(analysis CMakeParser.cpp RepositoryChecker.cpp)
add_executable(sec3 main.cpp)
target_link_libraries(sec3 PRIVATE analysis)

option(BUILD_TESTING "Собрать модульные тесты" OFF)
if(BUILD_TESTING)
    enable_testing()
    find_package(GTest CONFIG QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(sec3_tests tests.cpp)
    target_link_libraries(sec3_tests PRIVATE analysis GTest::gtest_main)
    configure_file(example/CMakeLists.txt example/CMakeLists.txt COPYONLY)
    configure_file(testdata/allowed.txt testdata/allowed.txt COPYONLY)
    include(GoogleTest)
    gtest_discover_tests(sec3_tests)
endif()
