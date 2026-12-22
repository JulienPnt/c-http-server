cmake_minimum_required(VERSION 3.20)

get_filename_component(PROJECT_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
project(${PROJECT_NAME})

file(GLOB MY_SOURCES src/*)

add_executable(${PROJECT_NAME} ${MY_SOURCES})
