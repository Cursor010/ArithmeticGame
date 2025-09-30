#include "Bullet.h"

Bullet::Bullet() : position_(0, 0), velocity_(0, 0), active_(false), speed_(400.0f) {
    sf::Vector2f size(12.0f, 6.0f);
    shape_.setSize(size);
    shape_.setFillColor(sf::Color::Black);
    shape_.setOrigin(size.x / 2.0f, size.y / 2.0f);
}

BulletSystem::BulletSystem() { }

void BulletSystem::createBullet(const sf::Vector2f& startPos, const sf::Vector2f& targetPos) {
    Bullet newBullet;
    newBullet.position_ = startPos;
    newBullet.active_ = true;

    sf::Vector2f direction = targetPos - startPos;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0) {
        newBullet.velocity_ = (direction / length) * newBullet.speed_;

        float angle = std::atan2(direction.y, direction.x) * 180.0f / 3.14159265f;
        newBullet.shape_.setRotation(angle);
    }
    else {
        newBullet.velocity_ = sf::Vector2f(0, 0);
    }

    newBullet.shape_.setPosition(newBullet.position_);
    bullets_.push_back(newBullet);
}


void BulletSystem::update(float deltaTime) {
    for (auto& bullet : bullets_) {
        if (!bullet.active_) continue;

        bullet.position_ += bullet.velocity_ * deltaTime;
        bullet.shape_.setPosition(bullet.position_);

        // Remove off-screen bullets
        if (bullet.position_.x > 850 || bullet.position_.y > 650 ||
            bullet.position_.x < -50 || bullet.position_.y < -50) {
            bullet.active_ = false;
        }
    }

    bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(),
        [](const Bullet& b) { return !b.active_; }), bullets_.end());
}

void BulletSystem::draw(sf::RenderWindow& window) const {
    for (const auto& bullet : bullets_) {
        if (bullet.active_) {
            window.draw(bullet.shape_);
        }
    }
}

void BulletSystem::clear() {
    bullets_.clear();
}

bool BulletSystem::checkCollision(const sf::Vector2f& targetPos, float radius) const {
    for (const auto& bullet : bullets_) {
        if (!bullet.active_) continue;
        
        float distance = std::sqrt(std::pow(bullet.position_.x - targetPos.x, 2) +
            std::pow(bullet.position_.y - targetPos.y, 2));

        if (distance < radius) {
            return true;
        }
    }
    return false;
}

bool BulletSystem::isBulletFlying() const {
    for (const auto& bullet : bullets_) {
        if (bullet.active_) return true;
    }
    return false;
}
