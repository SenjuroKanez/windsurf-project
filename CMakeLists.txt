cmake_minimum_required(VERSION 3.16)

project(Intrava VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

set(SOURCES
    src/main.cpp
    src/NetworkGraph.cpp
    src/MainWindow.cpp
)

set(HEADERS
    include/NetworkGraph.h
)

qt_add_executable(intrava
    ${SOURCES}
    ${HEADERS}
)

target_include_directories(intrava PRIVATE include)

target_link_libraries(intrava PRIVATE Qt6::Core Qt6::Widgets)

set_target_properties(intrava PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)