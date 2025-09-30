#include "Bullet.h"

Bullet::Bullet() : position(0, 0), velocity(0, 0), active(false), speed(400.0f) {
    sf::Vector2f size(12.0f, 6.0f);
    shape.setSize(size);
    shape.setFillColor(sf::Color::Black);
    shape.setOrigin(size.x / 2.0f, size.y / 2.0f);
}

BulletSystem::BulletSystem() {
}

void BulletSystem::createBullet(const sf::Vector2f& startPos, const sf::Vector2f& targetPos) {
    Bullet newBullet;
    newBullet.position = startPos;
    newBullet.active = true;

    sf::Vector2f direction = targetPos - startPos;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0) {
        newBullet.velocity = (direction / length) * newBullet.speed;

        float angle = std::atan2(direction.y, direction.x) * 180.0f / 3.14159265f;
        newBullet.shape.setRotation(angle);
    }
    else {
        newBullet.velocity = sf::Vector2f(0, 0);
    }

    newBullet.shape.setPosition(newBullet.position);
    bullets.push_back(newBullet);
}


void BulletSystem::update(float deltaTime) {
    for (auto& bullet : bullets) {
        if (!bullet.active) continue;

        bullet.position += bullet.velocity * deltaTime;
        bullet.shape.setPosition(bullet.position);

        // Remove off-screen bullets
        if (bullet.position.x > 850 || bullet.position.y > 650 ||
            bullet.position.x < -50 || bullet.position.y < -50) {
            bullet.active = false;
        }
    }

    // Clean up inactive bullets
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
        [](const Bullet& b) { return !b.active; }), bullets.end());
}

void BulletSystem::draw(sf::RenderWindow& window) const {
    for (const auto& bullet : bullets) {
        if (bullet.active) {
            window.draw(bullet.shape);
        }
    }
}

void BulletSystem::clear() {
    bullets.clear();
}

bool BulletSystem::checkCollision(const sf::Vector2f& targetPos, float radius) const {
    for (const auto& bullet : bullets) {
        if (!bullet.active) continue;

        float distance = std::sqrt(std::pow(bullet.position.x - targetPos.x, 2) +
            std::pow(bullet.position.y - targetPos.y, 2));

        if (distance < radius) {
            return true;
        }
    }
    return false;
}

bool BulletSystem::isBulletFlying() const {
    for (const auto& bullet : bullets) {
        if (bullet.active) return true;
    }
    return false;
}
