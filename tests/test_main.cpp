// tests/test_main.cpp
#include <gtest/gtest.h>
#include "enemy.h"
#include "game.h"

TEST(ScalingTest1, EnemiesAreFasterStrongerBiggerWithFunction) {
    Game game;
    
    game.addEnemy();

    float damageOne = game.enemies.back().damage;
    float moveSpeedOne = game.enemies.back().moveSpeed;
    sf::Vector2 sizeOne = game.enemies.back().body.getSize();

    game.addEnemy();

    float damageTwo = game.enemies.back().damage;
    float moveSpeedTwo = game.enemies.back().moveSpeed;
    sf::Vector2 sizeTwo = game.enemies.back().body.getSize();
    
    EXPECT_LT(damageOne, damageTwo);
    EXPECT_LT(moveSpeedOne, moveSpeedTwo);
    EXPECT_LT(sizeOne.x, sizeTwo.x);
    EXPECT_LT(sizeOne.y, sizeTwo.y);
}
