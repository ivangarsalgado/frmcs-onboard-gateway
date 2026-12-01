project(heartbeat 
    VERSION 1.0.0 
    LANGUAGES CXX
    DESCRIPTION "Plugin example. Just a heartbeat"
)

configure_file(
    version.h.in
    "${CMAKE_CURRENT_BINARY_DIR}/version.h"
    @ONLY
)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(heartbeat MODULE ${SOURCES})

target_link_libraries(heartbeat 
    PRIVATE 
        core)
