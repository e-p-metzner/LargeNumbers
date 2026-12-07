# Large Numbers
# MIT License (C) 2026 - , Enrico P. Metzner


cmake_minimum_required(VERSION 3.18)

cmake_policy(SET CMP0076 NEW)

project(LargeNumbers
    VERSION 0.0.1
    DESCRIPTION "Large Number library"
    LANGUAGES CXX)

add_library(${PROJECT_NAME}
    include/LargeNumbers/LNumber.h
    include/LargeNumbers/LConstants.h
    include/LargeNumbers/LMaths.h
    src/LNumber.cpp
    src/LConstants.cpp
    src/LMaths.cpp
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ./include
)

# list(APPEND CMAKE_INSTALL_RPATH ${CMAKE_INSTALL_FULL_LIBDIR})
# set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

target_compile_options(${PROJECT_NAME}
    PRIVATE
        -Wall
)
