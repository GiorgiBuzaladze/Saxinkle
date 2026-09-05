#pragma once
#include "enemy.h"
#include "player.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <vector>
#include <SFML/Network.hpp>

class Game {
public:
	Player player;
	Player playerTwo;
	std::vector<Enemy> enemies;
	bool gameOver = false;
	sf::RenderWindow window;
	sf::Clock spawnClock;
	sf::Clock attackClock;
	float attackCooldown;
	float scaleCoef = 1;

	sf::TcpSocket socket;
	sf::TcpListener listener;

	std::string givenIp;

	void scaleUpEnemy(Enemy& givenEnemy);

	void startGame();
	void checkLocation();
	void endGame();
	void addEnemy();
	void render();
	void handleInput();

	void sendInput();
	Direction receiveInput();

	void sendPackets();
	void receivePackets();

	void runAsHost();
	void runAsClient();

	bool connectAsHost();
	bool connectAsClient();
};