cmake_minimum_required(VERSION 3.16)
project(PotuzhnyakaFlash VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(PotuzhnyakaFlash
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/CommandRunner.h
    src/CommandRunner.cpp
)

qt_add_resources(PotuzhnyakaFlash "resources"
    PREFIX "/"
    BASE "assets"
    FILES "assets/icon.png"
)


target_link_libraries(PotuzhnyakaFlash PRIVATE Qt6::Widgets)
