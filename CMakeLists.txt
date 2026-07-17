cmake_minimum_required(VERSION 4.2)

set(CMAKE_CXX_STANDARD 20)

include_directories("include/")

include_directories("try/")

aux_source_directory("src/" SOURCE_FILES)

project(BankApp)

add_executable(
    BankApp 
    ${SOURCE_FILES}
    try/main.cpp
)
