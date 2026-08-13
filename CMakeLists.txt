cmake_minimum_required(VERSION 3.20)
project(SurvivalArena)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(app main.cpp "entity.h" "enemy.h" "game.h" "player.cpp" "enemy.cpp" "game.cpp")
target_link_libraries(app PRIVATE SFML::Graphics SFML::Window SFML::System)