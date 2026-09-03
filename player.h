#pragma once
#include "entity.h"

enum class Direction {
	W,
	A,
	S,
	D,
	NONE
};

class Player : public Entity {
public:
	Player();
	int health;
	bool isAlive = true;
	void move(Direction dir);
};