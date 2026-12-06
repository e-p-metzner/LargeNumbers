# Large Numbers
# MIT License (C) 2026 - , Enrico P. Metzner


cmake_minimum_required(VERSION 3.18)

cmake_policy(SET CMP0076 NEW)
include(FetchContent)

project(LargeNumbers
    VERSION 0.0.1
    DESCRIPTION "Large Number library"
    LANGUAGES CXX)

add_library(${PROJECT_NAME})

# list(APPEND CMAKE_INSTALL_RPATH ${CMAKE_INSTALL_FULL_LIBDIR})
# set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

set(CMAKE_BUILD_TYPE Release)

target_compile_options(${PROJECT_NAME}
    PRIVATE
        -Wall
)

target_sources(${PROJECT_NAME}
    PRIVATE
        src/LNumber.h
        src/LNumber.cpp
        # src/LComplex.h
        # src/LComplex.cpp
        src/LConstants.h
        src/LConstants.cpp
        src/LMaths.h
        src/LMaths.cpp
        # src/LMathC.h
        # src/LMathC.cpp
)

# add_subdirectory(analysis)
# add_subdirectory(numeric)
# add_subdirectory(random)
# add_subdirectory(special)
