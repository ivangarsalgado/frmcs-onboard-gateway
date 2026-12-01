configure_file(
    version.h.in
    "${CMAKE_CURRENT_BINARY_DIR}/version.h"
    @ONLY
)

add_executable(app.frmcs src/main.cpp)

target_include_directories(app.frmcs PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

target_compile_definitions(app.frmcs PRIVATE BOOST_DLL_USE_STD_FS)

target_link_libraries(app.frmcs PRIVATE 
    core
    Boost::program_options
    ${CMAKE_DL_LIBS})

