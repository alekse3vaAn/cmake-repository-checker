cmake_minimum_required(VERSION 3.16)
project(Example)
include(FetchContent)

FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY "https://github.com/SFML/SFML.git"
    GIT_TAG 2.6.1
)

FetchContent_Declare(sockpp GIT_REPOSITORY https://github.com/fpagliughi/sockpp.git GIT_TAG master)
