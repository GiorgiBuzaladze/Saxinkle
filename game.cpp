#include "game.h"
#include <iostream>

void Game::startGame() {
	window.create(
		sf::VideoMode({1920, 1080}),
		"Game"
	);
	window.setFramerateLimit(144);

	enemy.body.setPosition({ 450, 300 });
	enemy.body.setSize({ 30, 30 });
	enemy.body.setFillColor(sf::Color::Red);
	player.body.setPosition({ 1200, 1500 });
	player.body.setSize({ 23, 23 });
	player.body.setFillColor(sf::Color::Green);
}
void Game::handleInput() {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
		player.move(Direction::W);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
		player.move(Direction::S);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
		player.move(Direction::A);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
		player.move(Direction::D);
	}
}
void Game::render() {
	window.clear();
	window.draw(player.body);
	window.draw(enemy.body);
	window.display();
}
void Game::checkLocation() {
	if (player.body.getGlobalBounds().findIntersection(enemy.body.getGlobalBounds())) {
		gameOver = true;
		return;
	}
	enemy.moveToPlayer(player.body.getPosition());
}
void Game::endGame() {
	std::cout << "You Have Died!\n";
	window.close();
}
void Game::run() {
	startGame();
	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}
		handleInput();
		checkLocation();
		render();
		if (gameOver) {
			endGame();
		}
	}
}