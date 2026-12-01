cmake_minimum_required(VERSION 4.0.0)

project(frmcs-ob-gateway 
    VERSION 1.0.0 
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26 CACHE STRING "C++ standard")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

find_package(Boost CONFIG QUIET COMPONENTS program_options)

if(NOT Boost_FOUND)
    message(FATAL_ERROR
        "Boost.Program_options not found. Install Boost with Program_options "
        "or set -DBoost_DIR to the directory "
        "containing BoostConfig.cmake.")
endif()

find_package(Threads REQUIRED)

find_package(spdlog CONFIG REQUIRED)

add_subdirectory(core)
add_subdirectory(app)
add_subdirectory(heartbeat)
