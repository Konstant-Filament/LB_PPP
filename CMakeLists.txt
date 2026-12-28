cmake_minimum_required(VERSION 4.4)
project(LB_ßß)

set(CMAKE_CXX_STANDARD 17)

add_executable(LB_PPP
        main.cpp
        app.cpp
        app.h
        date.h
        date.cpp)
configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/holidays.txt
        ${CMAKE_CURRENT_BINARY_DIR}/holidays.txt
        COPYONLY
)