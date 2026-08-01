cmake_minimum_required(VERSION 3.16)

project(EmbeddedAccessControl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

enable_testing()

add_library(
    EmbeddedAccessControl
    src/AccessControlAPI.cpp
    src/EmbeddedDevice.cpp
)

target_include_directories(
    EmbeddedAccessControl
    PUBLIC
    include
)

add_executable(
    demo
    examples/demo.cpp
)

target_link_libraries(
    demo
    PRIVATE
    EmbeddedAccessControl
)

add_executable(
    access_control_tests
    tests/access_control_tests.cpp
)

target_link_libraries(
    access_control_tests
    PRIVATE
    EmbeddedAccessControl
)

add_test(NAME access_control_tests COMMAND access_control_tests)