cmake_minimum_required(VERSION 3.20)
project(PreyPredatorSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(PreyPredatorSimulation
    src/main.cpp
    src/olcPixelGameEngine.cpp
    src/SimulationApp.cpp
    src/SimulationApp.h
    src/World.cpp
    src/World.h
    src/StatsTracker.cpp
    src/StatsTracker.h
    src/Genome.h
    src/Random.h
    src/SimulationConfig.h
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
