cmake_minimum_required(VERSION 3.11)
project(WordCounter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ICU REQUIRED COMPONENTS uc i18n)

add_executable(programa main.cpp mylib.cpp)

target_link_libraries(programa PRIVATE ICU::uc ICU::i18n)