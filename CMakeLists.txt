cmake_minimum_required(VERSION 3.16)

project(search_words LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 COMPONENTS Core Widgets Sql REQUIRED)


add_subdirectory(utils)

add_executable(search_words
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui


    settings.ini
)

add_executable(indexator indexator.cpp)

target_link_libraries(search_words PRIVATE util Qt5::Widgets Qt5::Core Qt5::Sql)

target_link_libraries(indexator PRIVATE util Qt5::Widgets Qt5::Core Qt5::Sql)

configure_file(settings.ini settings.ini COPYONLY)
