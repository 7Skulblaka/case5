cmake_minimum_required(VERSION 3.14)
project(synergy_html LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(generate_html generate_html.cpp)

if(MSVC)
    target_compile_options(generate_html PRIVATE /utf-8)
endif()

add_custom_command(TARGET generate_html POST_BUILD
    COMMAND generate_html "${CMAKE_SOURCE_DIR}/output/synergy_info.html"
    COMMENT "Генерация synergy_info.html"
)
