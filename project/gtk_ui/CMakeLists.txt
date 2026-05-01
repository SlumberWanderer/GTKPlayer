project("gtk_ui")

find_package(PkgConfig REQUIRED)

pkg_check_modules(GTKMM REQUIRED IMPORTED_TARGET gtkmm-4.0)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/player_window.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    player_engine      
    PkgConfig::GTKMM   
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    include           
)