cmake_minimum_required(VERSION 3.20)
project(V86 VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(v86
    src/main.cpp
    src/cpu.cpp
    src/memory.cpp
)
target_include_directories(v86 PRIVATE include)

add_executable(v86asm
    src/assembler_main.cpp
    src/assembler.cpp
)
target_include_directories(v86asm PRIVATE include)

include(CTest)
if(BUILD_TESTING)
    add_executable(v86_tests
        tests/cpu_tests.cpp
        src/cpu.cpp
        src/memory.cpp
    )
    target_include_directories(v86_tests PRIVATE include)
    add_test(NAME cpu_tests COMMAND v86_tests)

    add_executable(v86_assembler_tests tests/assembler_tests.cpp src/assembler.cpp)
    target_include_directories(v86_assembler_tests PRIVATE include)
    add_test(NAME assembler_tests COMMAND v86_assembler_tests)
endif()
