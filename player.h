#pragma once
#include "entity.h"

enum class Direction {
	W,
	A,
	S,
	D
};

class Player : public Entity {
public:
	Player();
	void move(Direction dir);
};