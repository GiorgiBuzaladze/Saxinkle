#include "enemy.h"

Enemy::Enemy() {
	moveSpeed = 3.f;
}
void Enemy::moveToPlayer(sf::Vector2f playerPos) {
	body.move(((playerPos - body.getPosition()).normalized()) * moveSpeed);
}