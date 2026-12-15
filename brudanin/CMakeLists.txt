cmake_minimum_required(VERSION 3.16)
project(SimplePaint LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(SimplePaint
    src/main.cpp src/shape.hpp src/shape.cpp
    src/canvas.hpp src/canvas.cpp
    src/mainwindow.hpp src/mainwindow.cpp)
target_link_libraries(SimplePaint PRIVATE Qt6::Widgets)
