cmake_minimum_required(VERSION 3.16)
project(physim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(physim src/main.cpp)
target_include_directories(physim PRIVATE include)
target_link_libraries(physim PRIVATE sfml-graphics sfml-window sfml-system)