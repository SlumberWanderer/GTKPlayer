project("player_engine")

find_package(PkgConfig REQUIRED)

pkg_check_modules(GSTREAMER REQUIRED IMPORTED_TARGET gstreamer-1.0)
pkg_check_modules(GTKMM REQUIRED IMPORTED_TARGET gtkmm-4.0)

add_library(${PROJECT_NAME} STATIC 
    src/media_core.cpp
)

target_link_libraries(${PROJECT_NAME} 
    PUBLIC 
    PkgConfig::GSTREAMER
    PkgConfig::GTKMM      
)

target_include_directories(${PROJECT_NAME}
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)