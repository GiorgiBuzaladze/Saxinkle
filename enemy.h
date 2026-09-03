#pragma once
#include "entity.h"
#include <SFML/System/Vector2.hpp>

class Enemy : public Entity {
public:
	Enemy();
	int damage;
	static bool isFarEnough(sf::Vector2f player, sf::Vector2f enemy, float minDistance);
	void moveToPlayer(sf::Vector2f playerPos);
};

