cmake_minimum_required(VERSION 4.0)
project(CNotepad C)

set(CMAKE_C_STANDARD 11)

add_executable(CNotepad main.c editor.c CNotepad.rc)

if (WIN32)
    set_target_properties(CNotepad PROPERTIES WIN32_EXECUTABLE TRUE)
endif()