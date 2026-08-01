cmake_minimum_required(VERSION 3.15)
project(Tape)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Tape
    src/main.cpp
    src/SortTape.cpp
    src/tape.cpp
)

target_include_directories(Tape PRIVATE src)


add_executable(tests
    tests/tests.cpp
    src/SortTape.cpp
    src/tape.cpp
)

target_include_directories(tests PRIVATE src)