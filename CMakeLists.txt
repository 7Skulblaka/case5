cmake_minimum_required(VERSION 3.14)
project(googletest_examples LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# --- Юнит-тесты (как раньше) ---
add_executable(test_queue tests/test_queue.cpp)
target_include_directories(test_queue PRIVATE include)
target_link_libraries(test_queue GTest::gtest_main)
add_test(NAME test_queue COMMAND test_queue)

add_executable(test_heap tests/test_heap.cpp)
target_include_directories(test_heap PRIVATE include)
target_link_libraries(test_heap GTest::gtest_main)
add_test(NAME test_heap COMMAND test_heap)

add_executable(test_binary_tree tests/test_binary_tree.cpp)
target_include_directories(test_binary_tree PRIVATE include)
target_link_libraries(test_binary_tree GTest::gtest_main)
add_test(NAME test_binary_tree COMMAND test_binary_tree)

# --- Генератор HTML-страницы ---
add_executable(generate_html src/generate_html.cpp)

# Цель, которая собирает и сразу запускает генератор,
# записывая результат в <корень проекта>/output/synergy_info.html
add_custom_target(run_generate_html ALL
    COMMAND generate_html "${CMAKE_SOURCE_DIR}/output/synergy_info.html"
    DEPENDS generate_html
    COMMENT "Генерация synergy_info.html"
)