cmake_minimum_required(VERSION 3.26.4)
project(rockstar)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib CONFIG REQUIRED)
if(APPLE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address")
elseif(UNIX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread -fsanitize=address -fsanitize=undefined")
endif()

add_executable(rockstar main.cpp
        assets.h
        globals.h
        graphics.h
        keypad.h
        utilities.h)
target_link_libraries(rockstar PRIVATE raylib)