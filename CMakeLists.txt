cmake_minimum_required(VERSION 3.20)
project(SurvivalArena)

find_package(SFML 3 COMPONENTS Graphics Window Network System REQUIRED)

add_library(gamecore player.cpp enemy.cpp game.cpp)
target_include_directories(gamecore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(gamecore PUBLIC SFML::Graphics SFML::Window SFML::System SFML::Network)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE gamecore)

enable_testing()
find_package(GTest CONFIG REQUIRED)
add_executable(tests tests/test_main.cpp)
target_link_libraries(tests PRIVATE gamecore GTest::gtest GTest::gtest_main)
add_test(NAME AllTests COMMAND tests)