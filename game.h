#pragma once
#include "enemy.h"
#include "player.h"
#include <SFML/Graphics/RenderWindow.hpp>

class Game {
public:
	Player player;
	Enemy enemy;
	bool gameOver = false;
	sf::RenderWindow window;

	void startGame();
	void checkLocation();
	void endGame();
	void render();
	void handleInput();
	void run();
};