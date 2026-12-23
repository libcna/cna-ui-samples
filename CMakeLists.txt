# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.25)

project(CNAUISamples DESCRIPTION "JavaFX sample applications of others, ported to CNAUI" LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON) # as CNAUI, whose programs link CNA with -z nocopyreloc

# CNAUI is a sibling checkout; it finds CNA next to itself. Its tests and examples are not built here.
set(CNAUI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../cna-ui" CACHE PATH "CNAUI source checkout")
if(NOT EXISTS "${CNAUI_ROOT}/CMakeLists.txt")
    message(FATAL_ERROR "CNAUI was not found at '${CNAUI_ROOT}'. Clone it next to this repository or pass -DCNAUI_ROOT=<path>.")
endif()
add_subdirectory("${CNAUI_ROOT}" cna-ui)

add_subdirectory(fx-ui-controls)
add_subdirectory(hellofx)
add_subdirectory(ensemble8)
