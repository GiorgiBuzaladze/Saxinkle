#include "enemy.h"

Enemy::Enemy() {
	moveSpeed = 2.f;
	body.setFillColor(sf::Color::Red);
	damage = 50;
}
void Enemy::moveToPlayer(sf::Vector2f playerPos) {
	body.move(((playerPos - body.getPosition()).normalized()) * moveSpeed);
}
bool Enemy::isFarEnough(sf::Vector2f player, sf::Vector2f enemy, float minDistance) {
	if ((player - enemy).length() <= minDistance) {
		return false;
	}
	else {
		return true;
	}
}