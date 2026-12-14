cmake_minimum_required(VERSION 3.16)

project(miniSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED IMPORTED_TARGET libgpiod)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(
    miniSystem
    main.cpp
    systemWindow.cpp
    systemWindow.h
    miniSystem.qrc
    ../shared/PhysicalHomeButton.cpp 
    ../shared/PhysicalHomeButton.h
)

target_link_libraries(
    miniSystem
    PRIVATE
    Qt6::Widgets
    Qt6::Network
    PkgConfig::GPIOD
)