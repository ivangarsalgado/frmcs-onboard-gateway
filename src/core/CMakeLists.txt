project(core 
    VERSION 1.0.0 
    LANGUAGES CXX
    DESCRIPTION "Head of plugins."
)

configure_file(
    version.h.in
    "${CMAKE_CURRENT_BINARY_DIR}/version.h"
    @ONLY
)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(core SHARED ${SOURCES})

target_include_directories(core 
    PUBLIC 
        "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(core
    PUBLIC
        Boost::headers
        Threads::Threads
    PRIVATE
        spdlog::spdlog
)
