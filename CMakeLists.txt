cmake_minimum_required(VERSION 3.20)
project(lab06_pharmacy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pharmacy INTERFACE)
target_include_directories(
    pharmacy INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(pharmacy_lab src/main.cpp "include/pharmacy.h")
target_link_libraries(pharmacy_lab PRIVATE pharmacy)

add_executable(test_hierarchy tests/test_hierarchy.cpp "include/pharmacy.h")
target_link_libraries(test_hierarchy PRIVATE pharmacy)

add_executable(diamond_experiment experiments/diamond.cpp "include/pharmacy.h")

if(MSVC)
    target_compile_options(pharmacy_lab PRIVATE /W4 /utf-8)
    target_compile_options(test_hierarchy PRIVATE /W4 /utf-8)
    target_compile_options(diamond_experiment PRIVATE /W4 /utf-8)
else()
    target_compile_options(pharmacy_lab PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(test_hierarchy PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(diamond_experiment PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME hierarchy COMMAND test_hierarchy)