#pragma once
#include "entity.h"
#include <SFML/System/Vector2.hpp>

class Enemy : public Entity {
public:
	Enemy();
	void moveToPlayer(sf::Vector2f playerPos);
};

