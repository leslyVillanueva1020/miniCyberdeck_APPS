cmake_minimum_required(VERSION 3.16)

project(CyberdeckLauncher)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED IMPORTED_TARGET libgpiod)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(
    CyberdeckLauncher
    main.cpp
    HomeWindow.cpp
    HomeWindow.h
    launcher.qrc
    ../shared/PhysicalHomeButton.cpp
    ../shared/PhysicalHomeButton.h
)

target_link_libraries(
    CyberdeckLauncher
    PRIVATE
    Qt6::Widgets
    PkgConfig::GPIOD
)