cmake_minimum_required(VERSION 3.21)
project(tic_tac_toe VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
include(CTest)
include(GNUInstallDirs)

option(TTT_BUILD_GUI "Build the SFML desktop game" ON)
option(TTT_USE_SYSTEM_SFML "Look for an installed SFML 2.6 first" ON)
option(TTT_FETCH_SFML "Download SFML 2.6.2 if needed" ON)

function(ttt_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    endif()
endfunction()

add_library(ttt_core STATIC src/core/game.cpp)
target_include_directories(ttt_core PUBLIC src)
target_compile_features(ttt_core PUBLIC cxx_std_17)
ttt_warnings(ttt_core)

if(TTT_BUILD_GUI)
    include(cmake/SFML.cmake)
    include(cmake/EmbedFont.cmake)

    add_library(ttt_ui STATIC src/ui/board_view.cpp)
    target_link_libraries(ttt_ui PUBLIC ttt_core sfml-graphics)
    ttt_warnings(ttt_ui)

    add_executable(tic-tac-toe src/main.cpp src/app/application.cpp)
    target_include_directories(tic-tac-toe PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
    target_link_libraries(tic-tac-toe PRIVATE ttt_ui)
    ttt_warnings(tic-tac-toe)

    if(WIN32)
        set_target_properties(tic-tac-toe PROPERTIES WIN32_EXECUTABLE TRUE)
        target_link_libraries(tic-tac-toe PRIVATE sfml-main)
        add_custom_command(TARGET tic-tac-toe POST_BUILD
            COMMAND ${CMAKE_COMMAND}
                "-DDLLS=$<TARGET_RUNTIME_DLLS:tic-tac-toe>"
                "-DDESTINATION=$<TARGET_FILE_DIR:tic-tac-toe>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CopyRuntimeDlls.cmake"
            VERBATIM)
        install(FILES $<TARGET_RUNTIME_DLLS:tic-tac-toe> DESTINATION ${CMAKE_INSTALL_BINDIR})
    endif()

    install(TARGETS tic-tac-toe RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(FILES assets/fonts/OFL.txt DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/tic-tac-toe)
endif()

if(BUILD_TESTING)
    add_executable(game_tests tests/game_tests.cpp)
    target_link_libraries(game_tests PRIVATE ttt_core)
    ttt_warnings(game_tests)
    add_test(NAME game_rules COMMAND game_tests)

    if(TTT_BUILD_GUI)
        add_executable(board_view_tests tests/board_view_tests.cpp)
        target_link_libraries(board_view_tests PRIVATE ttt_ui)
        ttt_warnings(board_view_tests)
        add_test(NAME board_hit_testing COMMAND board_view_tests)
    endif()
endif()
