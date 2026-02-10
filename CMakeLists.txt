set(PROJECT_NAME chip8)

cmake_minimum_required(VERSION 3.10 FATAL_ERROR)
project(${PROJECT_NAME} VERSION 0.1 LANGUAGES CXX)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/src")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/libs")

