#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <cmath>

struct Bullet {
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::RectangleShape shape;
    bool active;
    float speed;

    Bullet();
};

class BulletSystem {
public:
    BulletSystem();

    void createBullet(const sf::Vector2f& startPos, const sf::Vector2f& targetPos);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;
    void clear();
    bool isBulletFlying() const;
    bool checkCollision(const sf::Vector2f& targetPos, float radius) const;

private:
    std::vector<Bullet> bullets;
};

#endif // BULLET
