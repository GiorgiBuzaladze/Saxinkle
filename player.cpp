#include "player.h"

Player::Player() {
	moveSpeed = 5.f;
}
void Player::move(Direction dir) {
	sf::Vector2f offset;
	switch (dir) {
		case Direction::W: offset = { 0.f, -1.f }; break;
		case Direction::S: offset = { 0.f, 1.f }; break;
		case Direction::A: offset = { -1.f, 0.f }; break;
		case Direction::D: offset = { 1.f, 0.f }; break;
	}
	body.move(offset * moveSpeed);
}