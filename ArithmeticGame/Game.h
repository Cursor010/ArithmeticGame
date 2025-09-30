#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>
#include "Enemy.h"
#include "Hero.h"
#include "UIManager.h"
#include "Animator.h"
#include "Bullet.h"

enum class EnemyState {
    ENTERING,
    BATTLE,
    LEAVING,
    DEAD
};

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update();
    void render();
    void handleTextInput(const sf::Event& event);
    void checkAnswer();
    void handleSwordHit();
    void handleEnemyBulletHit();
    void nextEnemy();
    void startEnemyEntrance();
    void updateEnemyState(float deltaTime);
    void initTextures();
    void initGameObjects();
    void resetGame();
    void loadHighScore();
    void saveHighScore();
    void applyDragonColor(sf::Sprite& sprite, const std::string& color);
    bool isCurrentEnemyTroll() const;
    sf::Vector2f getEnemyHitPoint() const;

    sf::RenderWindow window;

    // Textures
    sf::Texture backgroundTexture;
    sf::Texture heroAnimTexture;
    sf::Texture dragonAnimTexture;
    sf::Texture trollAnimTexture;
    sf::Texture flameTexture;
    sf::Texture swordTexture;
    sf::Texture scrollTexture;

    // Sprites
    sf::Sprite backgroundSprite;
    sf::Sprite heroAnimSprite;
    sf::Sprite dragonAnimSprite;
    sf::Sprite trollAnimSprite;
    sf::Sprite flameSprite;
    sf::Sprite swordSprite;
    sf::Sprite scrollSprite;

    // Game objects
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::unique_ptr<Hero> hero;

    // Animators
    std::unique_ptr<Animator> heroAnimator;
    std::unique_ptr<Animator> dragonAnimator;
    std::unique_ptr<Animator> trollAnimator;
    std::unique_ptr<Animator> flameAnimator;

    // UI
    UIManager uiManager;
    BulletSystem enemyBulletSystem;

    // Game state
    int currentEnemyIndex;
    bool gameOver;
    bool victory;
    int highScore;
    std::string inputText;

    // Enemy state
    Enemy* currentTargetEnemy;
    bool isFlameAnimPlaying;
    EnemyState enemyState;
    sf::Vector2f enemyCurrentPosition;
    float enemySpeed;
    bool waitForEnemyArrival;

    // Hero state
    bool heroDeadVisualActive = false;

    // Effects
    bool isHitEffectActive;
    bool isHeroHitEffectActive;
    float hitEffectTime;
    float heroHitEffectTime;

    // Sword system
    bool isSwordFlying;
    sf::Vector2f swordStartPosition;
    sf::Vector2f swordTargetPosition;
    float swordSpeed;
    float swordProgress;

    // Misc
    bool enemyFacingRight;

    // Timing
    sf::Clock gameClock;
};

#endif // GAME_H
