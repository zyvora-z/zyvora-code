cmake_minimum_required(VERSION 3.21)
project(ZyvoraCore VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
qt_add_executable(ZyvoraCore WIN32
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/systemmonitor.cpp
    src/systemmonitor.h
)
target_link_libraries(ZyvoraCore PRIVATE Qt6::Widgets)
target_compile_definitions(ZyvoraCore PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
if(MSVC)
  target_compile_options(ZyvoraCore PRIVATE /W4 /permissive-)
endif()
install(TARGETS ZyvoraCore RUNTIME DESTINATION .)
