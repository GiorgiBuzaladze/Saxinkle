#include "game.h"
#include <iostream>
#include <random>

void Game::startGame() {
	socket.setBlocking(false);
	window.create(
		sf::VideoMode({800, 600}),
		"Game"
	);
	window.setFramerateLimit(144);
	attackCooldown = 0.5f;
	player.body.setPosition({ 400, 300 });
	playerTwo.body.setPosition({ 500, 450 });
	addEnemy();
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
	playerTwo.move(receiveInput());
}
void Game::addEnemy() {
	std::mt19937 static gen(std::random_device{}());
	std::uniform_real_distribution<float> width(0, 800);
	std::uniform_real_distribution<float> height(0, 600);

	sf::Vector2f enemySpawnPos = { width(gen) , height(gen) };
	Enemy enemy;
	do {
		enemySpawnPos = { width(gen) , height(gen) };
	} while (!(Enemy::isFarEnough(player.body.getPosition(), enemySpawnPos, 50)));
	
	enemy.body.setPosition(enemySpawnPos);
	scaleUpEnemy(enemy);
	enemies.push_back(enemy);
}
void Game::scaleUpEnemy(Enemy& givenEnemy) {
	givenEnemy.moveSpeed *= scaleCoef;
	givenEnemy.body.setSize({ 15 * scaleCoef, 15 * scaleCoef });
	givenEnemy.damage *= scaleCoef;
	scaleCoef += 0.05; //or whatever seems fair for the gameplay
}
void Game::render() {
	window.clear();
	window.draw(player.body);
	window.draw(playerTwo.body);
	for (auto& enemy : enemies) {
		window.draw(enemy.body);
	}
	window.display();
}
void Game::checkLocation() {
	if (player.health <= 0) {
		player.isAlive = false;
	}
	if (playerTwo.health <= 0) {
		playerTwo.isAlive = false;
	}
	if (!(player.isAlive) && !(playerTwo.isAlive)) {
		gameOver = true;
		return;
	}
	for (auto& enemy : enemies) {
		if (player.body.getGlobalBounds().findIntersection(enemy.body.getGlobalBounds())) {
			if (attackClock.getElapsedTime().asSeconds() >= attackCooldown) {
				player.health -= enemy.damage;
				std::cout << "Damage dealt to player 1, current health: " << player.health << '\n';
				attackClock.restart();
			}
		}
		else if (playerTwo.body.getGlobalBounds().findIntersection(enemy.body.getGlobalBounds())) {
			if (attackClock.getElapsedTime().asSeconds() >= attackCooldown) {
				playerTwo.health -= enemy.damage;
				std::cout << "Damage dealt to player 2, current health: " << player.health << '\n';
				attackClock.restart();
			}
		}
		if ((enemy.body.getPosition() - player.body.getPosition()).length() < (enemy.body.getPosition() - playerTwo.body.getPosition()).length()) {
			enemy.moveToPlayer(player.body.getPosition());
		}
		else {
			enemy.moveToPlayer(playerTwo.body.getPosition());
		}
		
	}
}
void Game::sendPackets() {
	sf::Packet mainPacket;

	mainPacket << player.body.getPosition().x << player.body.getPosition().y << playerTwo.body.getPosition().x <<
		playerTwo.body.getPosition().y << player.health << playerTwo.health << player.isAlive << playerTwo.isAlive <<
		static_cast<std::uint32_t>(enemies.size()); 

	for (auto& enemy : enemies) {
		mainPacket << enemy.body.getPosition().x << enemy.body.getPosition().y << enemy.body.getSize().x << enemy.body.getSize().y;
	}
	
	mainPacket << gameOver;

	sf::Socket::Status status = socket.send(mainPacket);
	if (status == sf::Socket::Status::Done) {
		std::cout << "Data sent successfully!\n";
	}
	else {
		std::cout << "Data send incompletely!\n";
	}
}
void Game::receivePackets() {
	float playerOneX, playerTwoX, playerOneY, playerTwoY, playerOneHealth, playerTwoHealth, enemyX, enemyY, enemySizeX, enemySizeY;
	std::uint32_t enemyCount;
	bool playerOneAlive, playerTwoAlive, isGameOver;
	sf::Packet receivedPacket;

	sf::Socket::Status status = socket.receive(receivedPacket);
	if (status == sf::Socket::Status::NotReady) {
		return;
	}
	if (status != sf::Socket::Status::Done) {
		std::cout << "Packet reception failed, status: " << static_cast<int>(status) << "\n";
		return;
	}
	
	std::cout << "Pakcets received successfully!\n";

	receivedPacket >> playerOneX >> playerOneY >> playerTwoX >> playerTwoY >> playerOneHealth >> playerTwoHealth
		>> playerOneAlive >> playerTwoAlive >> enemyCount;

	sf::Vector2f playerOneLocation{ playerOneX, playerOneY };
	sf::Vector2f playerTwoLocation{ playerTwoX, playerTwoY };

	player.body.setPosition(playerOneLocation);
	playerTwo.body.setPosition(playerTwoLocation);

	player.health = playerOneHealth;
	playerTwo.health = playerTwoHealth;

	player.isAlive = playerOneAlive;
	playerTwo.isAlive = playerTwoAlive;


	enemies.clear();

	for (std::uint32_t i = 0; i < enemyCount; i++) {
		receivedPacket >> enemyX >> enemyY >> enemySizeX >> enemySizeY;
		Enemy enemy;
		enemy.body.setPosition({ enemyX, enemyY });
		enemy.body.setSize({ enemySizeX, enemySizeY });
		enemies.push_back(enemy);
	}

	receivedPacket >> isGameOver;
	gameOver = isGameOver;
}
void Game::sendInput() {
	sf::Packet inputPacket;
	Direction currentInput;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
		currentInput = Direction::W;
		playerTwo.body.setFillColor(sf::Color::Blue);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
		currentInput = Direction::A;
		playerTwo.body.setFillColor(sf::Color::Red);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
		currentInput = Direction::S;
		playerTwo.body.setFillColor(sf::Color::Yellow);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
		currentInput = Direction::D;
		playerTwo.body.setFillColor(sf::Color::Green);
	}
	else {
		currentInput = Direction::NONE;
	}
	inputPacket << static_cast<int>(currentInput);
	socket.send(inputPacket);

}
Direction Game::receiveInput() {
	sf::Packet receivedInputPacket;
	int receivedEnum;
	socket.receive(receivedInputPacket);
	receivedInputPacket >> receivedEnum;
	return static_cast<Direction>(receivedEnum);
}
void Game::endGame() {
	std::cout << "You Have Died!\n";
	window.close();
}
bool Game::connectAsHost() {
	if (listener.listen(55001) != sf::Socket::Status::Done) {
		std::cout << "listen() failed\n";
		return false;
	}
	std::cout << "Waiting for a client to connect...\n";
	if (listener.accept(socket) != sf::Socket::Status::Done) {
		std::cout << "accept() failed\n";
		return false;
	}
	std::cout << "New connection from " << socket.getRemoteAddress().value() << "\n";
	return true;
}
bool Game::connectAsClient() {
	std::optional<sf::IpAddress> hostIp = sf::IpAddress::resolve(givenIp);
	if (!hostIp.has_value()) {
		std::cout << "Could not resolve IP address: " << givenIp << "\n";
		return false;
	}
	if (socket.connect(*hostIp, 55001) != sf::Socket::Status::Done) {
		return false;
	}
	return true;
}
void Game::runAsHost() {
	if (!connectAsHost()) {
		std::cout << "Failed to establish connection, aborting.\n";
		return;
	}
	startGame();
	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}
		handleInput();
		checkLocation();
		sendPackets();
		render();
		if (spawnClock.getElapsedTime().asSeconds() >= 5.f) {
			addEnemy();
			spawnClock.restart();
		}
		if (gameOver) {
			endGame();
		}
	}
}
void Game::runAsClient() {
	if (!connectAsClient()) {
		std::cout << "Failed to establish connection, aborting.\n";
		return;
	}
	startGame();
	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}
		sendInput();
		receivePackets();
		render();
		if (gameOver) {
			endGame();
		}
	}
}