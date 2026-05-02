cmake_minimum_required(VERSION 3.16)
project(MedicineRush LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Source files ──────────────────────────────────────────
set(SOURCES
    main.cpp
    Game.cpp
    AssetManager.cpp
    Player.cpp
    ObstacleManager.cpp
    World.cpp
    HUD.cpp
    Renderer.cpp
    Particle.cpp
)

add_executable(MedicineRush ${SOURCES})

# ── SFML ──────────────────────────────────────────────────
find_package(SFML 2.5 COMPONENTS graphics audio window system REQUIRED)
target_link_libraries(MedicineRush
    sfml-graphics
    sfml-audio
    sfml-window
    sfml-system
)

# ── Copy assets next to binary ────────────────────────────
add_custom_command(TARGET MedicineRush POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:MedicineRush>/assets
    COMMENT "Copying assets..."
)
