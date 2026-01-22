cmake_minimum_required(VERSION 3.28.3)

project(Platformer)

include_directories(${PROJECT_SOURCE_DIR}/src/includes)

# find_package(SDL3 REQUIRED)
# find_package(SDL3_ttf REQUIRED)
# find_package(SDL3_image REQUIRED)
link_directories(${CMAKE_SOURCE_DIR}/lib)
# target_link_libraries(SDL3 SDL3_ttf)

add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCE_DIR}/src/main.c
    ${PROJECT_SOURCE_DIR}/src/application.c
    ${PROJECT_SOURCE_DIR}/src/tile_map.c
    ${PROJECT_SOURCE_DIR}/src/scene.c
    ${PROJECT_SOURCE_DIR}/src/scenes/main_scene.c
    ${PROJECT_SOURCE_DIR}/src/scenes/edit_scene.c
    ${PROJECT_SOURCE_DIR}/src/scenes/edit_exit_scene.c
    ${PROJECT_SOURCE_DIR}/src/scenes/main_menu_scene.c
    ${PROJECT_SOURCE_DIR}/src/scenes/ui_test_scene.c
    ${PROJECT_SOURCE_DIR}/src/scenes/win_scene.c
    ${PROJECT_SOURCE_DIR}/src/scenes/loose_scene.c
    ${PROJECT_SOURCE_DIR}/src/camera.c
    ${PROJECT_SOURCE_DIR}/src/display.c
    ${PROJECT_SOURCE_DIR}/src/display_ui_text.c
    ${PROJECT_SOURCE_DIR}/src/display_ui_button.c
    ${PROJECT_SOURCE_DIR}/src/global_scene_data.c
    ${PROJECT_SOURCE_DIR}/src/tile.c
    ${PROJECT_SOURCE_DIR}/src/tiles/0-air_tile.c
    ${PROJECT_SOURCE_DIR}/src/tiles/1-block_tile.c
    ${PROJECT_SOURCE_DIR}/src/tiles/2-rotator_tile.c
    ${PROJECT_SOURCE_DIR}/src/tiles/3-win_tile.c
    ${PROJECT_SOURCE_DIR}/src/tiles/4-loose_tile.c
    ${PROJECT_SOURCE_DIR}/src/tiles/5-enemy_spawner_tile.c
    ${PROJECT_SOURCE_DIR}/src/tiles/6-player_spawner_tile.c
    ${PROJECT_SOURCE_DIR}/src/display_ui.c
    ${PROJECT_SOURCE_DIR}/src/utilities.c
    ${PROJECT_SOURCE_DIR}/src/entity.c
    ${PROJECT_SOURCE_DIR}/src/entities/player.c
    ${PROJECT_SOURCE_DIR}/src/entities/enemy.c
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL3
    SDL3_ttf
    # SDL3_image
)

# include(AppImage.cmake)
# make_appimage(
#     EXE "./build/Platformer"
#     NAME "Platformer"
#     ICON "./GameIcon.png"
#     DIR_ICON "./GameIcon.png"
#     OUTPUT_NAME "./Platformer.appimage"
#     ASSETS "./fonts" "./lib"
# )