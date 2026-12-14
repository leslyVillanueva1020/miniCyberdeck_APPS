cmake_minimum_required(VERSION 3.16)

project(MiniNotes)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED IMPORTED_TARGET libgpiod)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(
    MiniNotes
    main.cpp
    NotesWindow.cpp
    NotesWindow.h
    NotebookTextEdit.cpp
    NotebookTextEdit.h
    ../shared/PhysicalHomeButton.cpp 
    ../shared/PhysicalHomeButton.h
)

target_link_libraries(
    MiniNotes
    PRIVATE
    Qt6::Widgets
    PkgConfig::GPIOD
)