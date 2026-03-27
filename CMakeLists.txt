cmake_minimum_required(VERSION 3.20)
project(pixel_sandbox LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(pixel_sandbox
  src/main.cpp
)

target_link_libraries(pixel_sandbox PRIVATE
  SFML::Graphics
  SFML::Window
  SFML::System
)