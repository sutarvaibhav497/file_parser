cmake_minimum_required(VERSION 3.22)

project(file_parser
        VERSION 0.1.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME}
        src/main.cpp
        src/parser.cpp
        src/csv_reader.cpp
        src/ini_reader.cpp
        src/json_reader.cpp
)

target_include_directories(${PROJECT_NAME}
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(${PROJECT_NAME}
        PRIVATE
        -Wall
        -Werror
        -Wpedantic
)

