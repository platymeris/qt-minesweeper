cmake_minimum_required(VERSION 3.20)
project(qt_minesweeper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(qt_minesweeper
    main.cpp
    mainwindow.cpp
    mainwindow.h
    minesweepergame.cpp
    minesweepergame.h
)

target_link_libraries(qt_minesweeper PRIVATE Qt6::Widgets)
