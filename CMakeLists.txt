cmake_minimum_required(VERSION 3.20)
project(PreyPredatorSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(PreyPredatorSimulation
    src/main.cpp
    src/olc_pixel_game_engine.cpp
    src/simulation_app.cpp
    src/simulation_app.h
    src/world.cpp
    src/world.h
    src/stats_tracker.cpp
    src/stats_tracker.h
    src/genome.h
    src/random.h
    src/simulation_config.h
    external/olcPixelGameEngine.h
)

target_include_directories(PreyPredatorSimulation PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/external
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(WIN32)
    target_link_libraries(PreyPredatorSimulation PRIVATE
        user32 gdi32 opengl32 gdiplus Shlwapi dwmapi
    )
endif()
