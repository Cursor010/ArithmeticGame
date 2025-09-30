#include "Game.h"
#include "RedDragon.h"
#include "GreenDragon.h"
#include "BlackDragon.h"
#include "NumberGuessTroll.h"
#include "PrimeTroll.h"
#include "FactorTroll.h"
#include "Hero.h"
#include <fstream>
#include <iostream>
#include <filesystem>

// Game implementation
Game::Game() :
    window(sf::VideoMode::getDesktopMode(), "Arithmetic Dragons", sf::Style::Fullscreen),
    currentEnemyIndex(0), gameOver(false), victory(false),
    highScore(0), currentTargetEnemy(nullptr),
    uiManager(), isFlameAnimPlaying(false),
    flameAnimator(nullptr), dragonAnimator(nullptr), heroAnimator(nullptr), trollAnimator(nullptr),
    enemyState(EnemyState::ENTERING), enemyCurrentPosition(0, 0),
    enemySpeed(300.0f), waitForEnemyArrival(true),
    isHitEffectActive(false), hitEffectTime(0.0f),
    isSwordFlying(false), swordSpeed(500.0f), swordProgress(0.0f),
    enemyFacingRight(false), isHeroHitEffectActive(false), heroHitEffectTime(0.0f),
    heroDeadVisualActive(false) // <-- добавлено
{
    // Устанавливаем view с фиксированным размером 800x600
    sf::View view(sf::FloatRect(0, 0, 800, 600));
    window.setView(view);

    // Load resources
    if (!uiManager.loadFont("../assets/fonts/rs.ttf")) {
        std::cout << "Failed to load font!" << std::endl;
    }

    initTextures();
    resetGame();
    loadHighScore();
}

void Game::initTextures() {
    // Load background
    sf::Image backgroundImage;
    if (backgroundImage.loadFromFile("../assets/textures/background.png")) {
        backgroundTexture.loadFromImage(backgroundImage);
        backgroundSprite.setTexture(backgroundTexture);
        float scaleX = 800.0f / backgroundTexture.getSize().x;
        float scaleY = 600.0f / backgroundTexture.getSize().y;
        backgroundSprite.setScale(scaleX, scaleY);
    }
    else {
        std::cout << "Failed to load background texture!" << std::endl;
    }

    // Load hero animation texture
    if (!heroAnimTexture.loadFromFile("../assets/textures/hero.png")) {
        std::cout << "Failed to load hero animation texture!" << std::endl;
    }

    // Load dragon animation texture
    if (!dragonAnimTexture.loadFromFile("../assets/textures/dragon.png")) {
        std::cout << "Failed to load dragon animation texture!" << std::endl;
    }

    // Load troll animation texture
    if (!trollAnimTexture.loadFromFile("../assets/textures/troll.png")) {
        std::cout << "Failed to load troll animation texture! Creating placeholder." << std::endl;
        sf::Image placeholder;
        placeholder.create(480, 480 * 4, sf::Color::Blue);
        trollAnimTexture.loadFromImage(placeholder);
    }

    // Load flame animation
    if (!flameTexture.loadFromFile("../assets/textures/flame.png")) {
        std::cout << "Failed to load flame texture!" << std::endl;
    }

    // Load sword texture
    if (!swordTexture.loadFromFile("../assets/textures/sword.png")) {
        std::cout << "Failed to load sword texture! Creating placeholder." << std::endl;
        sf::Image placeholder;
        placeholder.create(50, 20, sf::Color::Yellow);
        swordTexture.loadFromImage(placeholder);
    }
    swordSprite.setTexture(swordTexture);
    swordSprite.setOrigin(swordTexture.getSize().x / 2, swordTexture.getSize().y / 2);
    float swordScale = 0.13f;
    swordSprite.setScale(swordScale, swordScale);

    if (scrollTexture.loadFromFile("../assets/textures/scroll.png")) {
        scrollSprite.setTexture(scrollTexture);

        // Установим origin в точку по центру по X и по нижнему краю по Y
        // (origin в пикселях — используем размеры текстуры)
        float texW = static_cast<float>(scrollTexture.getSize().x);
        float texH = static_cast<float>(scrollTexture.getSize().y);
        scrollSprite.setOrigin(texW * 0.5f, texH + 30);

        // Подогнать ширину свитка под экран (например 90% ширины view 800)
        float desiredWidth = 800.0f * 0.37f; // можно изменить (0.85..0.95)
        float scale = desiredWidth / texW;
        scrollSprite.setScale(scale, scale);

        // Позиция: по центру X (400) и внизу Y (600)
        // origin.y = texH, после масштабирования нижний край окажется на y=600
        scrollSprite.setPosition(400.0f, 600.0f);
        float width = texW * scale;
        float height = texH * scale;
        float left = scrollSprite.getPosition().x - width * 0.5f;
        float top = scrollSprite.getPosition().y - height;

        // Отступы внутри свитка (подберите padding)
        float padding = 20.0f;
        sf::FloatRect scrollTextArea(left + padding, top + padding,
            width - 2.0f * padding, height - 2.0f * padding);

        // Передаём область в UIManager
        uiManager.setTextArea(scrollTextArea);
    }
    else {
        std::cout << "Failed to load scroll texture (croll.png)!" << std::endl;
    }
}

void Game::applyDragonColor(sf::Sprite& sprite, const std::string& color) {
    if (color == "Red") {
        sprite.setColor(sf::Color(255, 120, 120));
    }
    else if (color == "Green") {
        sprite.setColor(sf::Color(120, 255, 120));
    }
    else if (color == "Black") {
        sprite.setColor(sf::Color(80, 80, 80));
    }
    else {
        sprite.setColor(sf::Color::White);
    }
}

bool Game::isCurrentEnemyTroll() const {
    if (currentEnemyIndex >= enemies.size()) return false;
    std::string enemyName = enemies[currentEnemyIndex]->getName();
    return enemyName.find("Troll") != std::string::npos;
}

void Game::startEnemyEntrance() {
    enemyState = EnemyState::ENTERING;
    waitForEnemyArrival = true;
    isHitEffectActive = false;
    isSwordFlying = false;
    enemyBulletSystem.clear();
    enemyFacingRight = false;

    if (currentEnemyIndex < enemies.size()) {
        bool isTroll = isCurrentEnemyTroll();

        if (isTroll) {
            enemyCurrentPosition = sf::Vector2f(600, 380);
            enemyState = EnemyState::BATTLE;
            waitForEnemyArrival = false;
            uiManager.setQuestion(enemies[currentEnemyIndex]->getQuestion());

            // Start troll animation
            if (trollAnimator) {
                trollAnimator->switchAnimation("troll");
            }
        }
        else {
            enemyCurrentPosition = sf::Vector2f(900, 320);
            enemyFacingRight = false;

            // Reset dragon scale to face left
            if (dragonAnimator) {
                float dragonScale = 180.0f / 420.0f;
                dragonAnimSprite.setScale(dragonScale, dragonScale);
            }
        }
    }
}

void Game::updateEnemyState(float deltaTime) {
    switch (enemyState) {
    case EnemyState::ENTERING: {
        enemyCurrentPosition.x -= enemySpeed * deltaTime;

        if (enemyCurrentPosition.x <= 630) {
            enemyCurrentPosition.x = 630;
            enemyState = EnemyState::BATTLE;
            waitForEnemyArrival = false;

            if (currentEnemyIndex < enemies.size()) {
                uiManager.setQuestion(enemies[currentEnemyIndex]->getQuestion());
            }
        }
        break;
    }

    case EnemyState::LEAVING: {
        enemyCurrentPosition.x += enemySpeed * deltaTime;

        if (enemyCurrentPosition.x > 900) {
            enemyState = EnemyState::DEAD;
            hero->gainHealth(10);
            nextEnemy();
        }
        break;
    }

    case EnemyState::BATTLE: {
        break;
    }

    case EnemyState::DEAD: {
        break;
    }
    }

    // Update hit effect timer
    if (isHitEffectActive) {
        hitEffectTime -= deltaTime;
        if (hitEffectTime <= 0) {
            isHitEffectActive = false;
        }
    }

    // Update sword flight
    if (isSwordFlying) {
        // distance between start and target
        float dx = swordTargetPosition.x - swordStartPosition.x;
        float dy = swordTargetPosition.y - swordStartPosition.y;
        float travelDistance = std::sqrt(dx * dx + dy * dy);
        if (travelDistance < 1.0f) travelDistance = 1.0f; // защита от деления на 0

        // increment progress in "pixels" (swordSpeed treated as px/s)
        swordProgress += deltaTime * swordSpeed;

        // normalized progress t
        float t = swordProgress / travelDistance;
        if (t > 1.0f) t = 1.0f;

        // interpolate position
        sf::Vector2f newPos;
        newPos.x = swordStartPosition.x + (swordTargetPosition.x - swordStartPosition.x) * t;
        newPos.y = swordStartPosition.y + (swordTargetPosition.y - swordStartPosition.y) * t;
        swordSprite.setPosition(newPos);
        swordSprite.setRotation(t * 360.0f);

        // impact threshold (в пикселях) — можно подправить: 30..40 хорошо работает
// Динамический порог: минимум 20..30px, максимум 60px, пропорционально дистанции
        float impactThreshold = std::max(25.0f, std::min(60.0f, travelDistance * 0.04f));
        float distToTargetSq = (newPos.x - swordTargetPosition.x) * (newPos.x - swordTargetPosition.x)
            + (newPos.y - swordTargetPosition.y) * (newPos.y - swordTargetPosition.y);

        if (distToTargetSq <= impactThreshold * impactThreshold || t >= 1.0f) {
            // Зафиксировать меч в месте столкновения (без дальнейшего пролёта)
            swordSprite.setPosition(newPos);
            isSwordFlying = false;
            handleSwordHit();
        }
    }


    // Update enemy bullets for trolls
    if (enemyState == EnemyState::BATTLE && isCurrentEnemyTroll()) {
        enemyBulletSystem.update(deltaTime);

        // Check collision with hero
        if (enemyBulletSystem.checkCollision(sf::Vector2f(200, 350), 30.0f)) {
            handleEnemyBulletHit();
        }
    }

    // Update flame animation and handle its end
    if (isFlameAnimPlaying && flameAnimator) {
        flameAnimator->update(sf::seconds(deltaTime));

        if (flameAnimator->getEndAnim()) {
            // Анимация пламени закончилась — наносим урон и даём короткое покраснение
            isFlameAnimPlaying = false;

            if (currentEnemyIndex < enemies.size() && enemyState == EnemyState::BATTLE) {
                Enemy* currentEnemy = enemies[currentEnemyIndex].get();
                currentEnemy->attackTarget(hero.get());
                currentEnemy->generateNewQuestion();
                uiManager.setQuestion(currentEnemy->getQuestion());

                // После окончания анимации даём короткий красный эффект
                isHeroHitEffectActive = true;
                heroHitEffectTime = 0.3f;
            }
        }
    }

    // Update hero hit effect timer (работает для пули и для пламени — если был выставлен)
    if (isHeroHitEffectActive) {
        heroHitEffectTime -= deltaTime;
        if (heroHitEffectTime <= 0) {
            isHeroHitEffectActive = false;
        }
    }
}

sf::Vector2f Game::getEnemyHitPoint() const {
    if (currentEnemyIndex >= enemies.size()) return enemyCurrentPosition;

    if (isCurrentEnemyTroll()) {
        // Для тролля — центр спрайта (torso)
        sf::FloatRect b = trollAnimSprite.getGlobalBounds();
        return sf::Vector2f(b.left + b.width * 0.5f, b.top + b.height * 0.5f);
    }
    else {
        // Для дракона — смещённая точка груди/рта (зависит от спрайта и масштаба).
        // Подбираем немного левее центра и чуть ниже чтобы попадание происходило визуально "на теле"
        sf::FloatRect b = dragonAnimSprite.getGlobalBounds();
        return sf::Vector2f(b.left + b.width * 0.35f, b.top + b.height * 0.60f);
    }
}

void Game::initGameObjects() {
    heroAnimSprite.setPosition(200, 350);
}

void Game::resetGame() {
    std::cout << "Resetting game..." << std::endl;

    // Create enemies
    enemies.clear();
    enemies.push_back(std::make_unique<GreenDragon>());
    enemies.push_back(std::make_unique<PrimeTroll>());
    enemies.push_back(std::make_unique<RedDragon>());
    enemies.push_back(std::make_unique<BlackDragon>());
    enemies.push_back(std::make_unique<NumberGuessTroll>());
    enemies.push_back(std::make_unique<FactorTroll>());

    // Create hero
    hero = std::make_unique<Hero>("Math Knight", 100, 15);

    // Reset game state
    currentEnemyIndex = 0;
    inputText = "";
    gameOver = false;
    victory = false;
    currentTargetEnemy = nullptr;
    isFlameAnimPlaying = false;
    isHitEffectActive = false;
    hitEffectTime = 0.0f;
    isSwordFlying = false;
    swordProgress = 0.0f;
    enemyBulletSystem.clear();
    enemyFacingRight = false;
    isHeroHitEffectActive = false;
    heroHitEffectTime = 0.0f;

    // Initialize hero animation
    heroAnimSprite.setTexture(heroAnimTexture);
    heroAnimator = std::make_unique<Animator>(heroAnimSprite);
    Animator::Animation& heroAnim = heroAnimator->createAnimation("hero",
        &heroAnimTexture, sf::seconds(1.0f), true);

    int frameCount = 8;
    heroAnim.addFrames(sf::Vector2i(0, 0), sf::Vector2i(300, 270),
        sf::Vector2i(0, 270), 1, frameCount);

    float heroScale = 180.0f / 270.0f;
    heroAnimSprite.setScale(heroScale, heroScale);
    heroAnimSprite.setOrigin(150, 135);

    heroAnimSprite.setRotation(0.0f);
    heroAnimSprite.setColor(sf::Color::White);
    heroDeadVisualActive = false;

    // Initialize dragon animation
    dragonAnimSprite.setTexture(dragonAnimTexture);
    dragonAnimator = std::make_unique<Animator>(dragonAnimSprite);
    Animator::Animation& dragonAnim = dragonAnimator->createAnimation("dragon",
        &dragonAnimTexture, sf::seconds(2.0f), true);
    dragonAnim.addFrames(sf::Vector2i(0, 0), sf::Vector2i(1100, 1128),
        sf::Vector2i(0, 1128), 1, 28);

    float dragonScale = 180.0f / 420.0f;
    dragonAnimSprite.setScale(dragonScale, dragonScale);
    dragonAnimSprite.setOrigin(550, 510);

    // Initialize troll animation
    trollAnimSprite.setTexture(trollAnimTexture);
    trollAnimator = std::make_unique<Animator>(trollAnimSprite);
    Animator::Animation& trollAnim = trollAnimator->createAnimation("troll",
        &trollAnimTexture, sf::seconds(1.0f), true);

    // 4 frames vertically, each 480x480
    trollAnim.addFrames(sf::Vector2i(0, 0), sf::Vector2i(480, 480),
        sf::Vector2i(0, 480), 1, 4);

    float trollScale = 180.0f / 480.0f;
    trollAnimSprite.setScale(trollScale, trollScale);
    trollAnimSprite.setOrigin(240, 240);

    // Initialize flame animation
    flameSprite.setTexture(flameTexture);
    flameAnimator = std::make_unique<Animator>(flameSprite);
    Animator::Animation& flameAnim = flameAnimator->createAnimation("flame",
        &flameTexture, sf::seconds(1.5f), false);
    flameAnim.addFrames(sf::Vector2i(0, 0), sf::Vector2i(1920, 420),
        sf::Vector2i(0, 420), 1, 41);

    flameSprite.setPosition(280, 475);
    float flameScale = 180.0f / 540.0f;
    flameSprite.setScale(flameScale, flameScale);
    flameSprite.setOrigin(960, 540);

    // Start animations
    heroAnimator->switchAnimation("hero");
    dragonAnimator->switchAnimation("dragon");

    // Initialize UI
    uiManager.initializeUI();
    uiManager.hideGameOver();
    initGameObjects();

    startEnemyEntrance();
    uiManager.updateExperience(hero->getExperience(), highScore);
    uiManager.updateHeroHealth(*hero);
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
            return;
        }

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                window.close();
                return;
            }
            if (event.key.code == sf::Keyboard::R) {
                resetGame();
                return;
            }
        }

        if (gameOver && event.type == sf::Event::KeyPressed) {
            // раньше тут был рестарт по R — теперь это выше и всегда срабатывает
        }

        if (!gameOver && !isFlameAnimPlaying && enemyState == EnemyState::BATTLE &&
            !isSwordFlying && !enemyBulletSystem.isBulletFlying() &&
            event.type == sf::Event::TextEntered) {
            handleTextInput(event);
        }
    }
}

void Game::handleTextInput(const sf::Event& event) {
    const std::size_t MAX_LEN = 30;

    if (event.text.unicode == '\b') {
        if (!inputText.empty()) inputText.pop_back();
    }
    else if (event.text.unicode == '\r') {
        checkAnswer();
    }
    else if (event.text.unicode < 128 && event.text.unicode != '\t') {
        if (inputText.size() < MAX_LEN) {
            inputText += static_cast<char>(event.text.unicode);
        }
    }
    uiManager.setAnswer(inputText, true);
}

void Game::update() {
    if (gameOver) return;

    float deltaTime = gameClock.restart().asSeconds();

    // Update animations
    if (heroAnimator && !heroDeadVisualActive) heroAnimator->update(sf::seconds(deltaTime));
    if (dragonAnimator && currentEnemyIndex < enemies.size() && !isCurrentEnemyTroll()) {
        dragonAnimator->update(sf::seconds(deltaTime));
    }
    if (trollAnimator && currentEnemyIndex < enemies.size() && isCurrentEnemyTroll() && enemyState != EnemyState::DEAD) {
        trollAnimator->update(sf::seconds(deltaTime));
    }

    // Update enemy state (внутри уже обрабатывается flameAnim end и hero hit effect)
    updateEnemyState(deltaTime);

    // Update UI
    uiManager.update(deltaTime);
    uiManager.updateHeroHealth(*hero);

    if (currentEnemyIndex < enemies.size()) {
        uiManager.updateEnemyHealth(*enemies[currentEnemyIndex]);
    }

    uiManager.updateExperience(hero->getExperience(), highScore);

    // Check game state
    if (!hero->isAlive()) {
        gameOver = true;
        victory = false;
        uiManager.showGameOver(false);

        // Визуальный эффект: развернуть влево, положить и покрасить в красный
        if (!heroDeadVisualActive) {
            // Повернуть по горизонтали (влево) и положить на бок
            //heroAnimSprite.setScale(-std::abs(heroAnimSprite.getScale().x), heroAnimSprite.getScale().y); // face left
            heroAnimSprite.setRotation(-90.0f); // lie down
            // Немного опустить вниз, чтобы казалось что лежит на земле
            heroAnimSprite.setPosition(200.0f, 380.0f);
            heroAnimSprite.setColor(sf::Color(255, 100, 100)); // постоянный красный
            heroDeadVisualActive = true;
        }
    }
    else if (currentEnemyIndex >= enemies.size() && enemyState == EnemyState::DEAD) {
        gameOver = true;
        victory = true;
        uiManager.showGameOver(true);
    }

}

void Game::render() {
    window.clear(sf::Color::Black);
    window.draw(backgroundSprite);

    // Покраснение героя: теперь отображается и для случаев пуль и для пламени (пока флаг true)
    if (heroDeadVisualActive) {
        heroAnimSprite.setColor(sf::Color(255, 100, 100));
    }
    else if (isHeroHitEffectActive) {
        heroAnimSprite.setColor(sf::Color(255, 100, 100));
    }
    else {
        heroAnimSprite.setColor(sf::Color::White);
    }
    window.draw(heroAnimSprite);

    // Draw sword if flying
    if (isSwordFlying) {
        window.draw(swordSprite);
    }

    // Draw enemy bullets for trolls
    if (enemyState == EnemyState::BATTLE && isCurrentEnemyTroll()) {
        enemyBulletSystem.draw(window);
    }

    // Draw enemy
    if (currentEnemyIndex < enemies.size() && enemyState != EnemyState::DEAD) {
        std::string enemyName = enemies[currentEnemyIndex]->getName();
        std::string enemyColor = enemies[currentEnemyIndex]->getColor();
        bool isTroll = isCurrentEnemyTroll();

        if (isTroll) {
            if (isHitEffectActive) {
                trollAnimSprite.setColor(sf::Color(255, 100, 100));
            }
            else if (enemyColor == "Blue") {
                trollAnimSprite.setColor(sf::Color(100, 100, 255));
            }
            else {
                trollAnimSprite.setColor(sf::Color::White);
            }

            trollAnimSprite.setPosition(enemyCurrentPosition);

            // Flip troll if facing right
            if (enemyFacingRight) {
                trollAnimSprite.setScale(-std::abs(trollAnimSprite.getScale().x), trollAnimSprite.getScale().y);
            }
            else {
                trollAnimSprite.setScale(std::abs(trollAnimSprite.getScale().x), trollAnimSprite.getScale().y);
            }

            window.draw(trollAnimSprite);
        }
        else {
            if (dragonAnimator) {
                if (isHitEffectActive) {
                    dragonAnimSprite.setColor(sf::Color(255, 100, 100));
                }
                else {
                    applyDragonColor(dragonAnimSprite, enemyColor);
                }

                // Flip dragon if facing right
                if (enemyFacingRight) {
                    dragonAnimSprite.setScale(-std::abs(dragonAnimSprite.getScale().x), dragonAnimSprite.getScale().y);
                }
                else {
                    dragonAnimSprite.setScale(std::abs(dragonAnimSprite.getScale().x), dragonAnimSprite.getScale().y);
                }

                dragonAnimSprite.setPosition(enemyCurrentPosition);
                window.draw(dragonAnimSprite);
            }
        }

        // Draw flame animation for dragons (если проигрывается) — важно: он визуально идёт одновременно с краснением героя
        if (isFlameAnimPlaying && !isTroll) {
            window.draw(flameSprite);
        }
    }

    window.draw(scrollSprite);

    uiManager.draw(window);
    window.display();
}

void Game::checkAnswer() {
    if (currentEnemyIndex >= enemies.size() || enemyState != EnemyState::BATTLE ||
        isSwordFlying || isFlameAnimPlaying || enemyBulletSystem.isBulletFlying()) {
        return;
    }

    Enemy* currentEnemy = enemies[currentEnemyIndex].get();
    bool isTroll = isCurrentEnemyTroll();

    if (currentEnemy->checkAnswer(inputText)) {
        // Correct answer - hero attacks with sword
        isSwordFlying = true;
        swordProgress = 0.0f;
        swordStartPosition = sf::Vector2f(250, 350);
        swordTargetPosition = getEnemyHitPoint();
        swordSprite.setPosition(swordStartPosition);
        swordSprite.setRotation(0.0f);
        currentTargetEnemy = currentEnemy;
    }
    else {
        // Wrong answer - enemy attacks
        if (isTroll) {
            // Troll shoots bullet
            enemyBulletSystem.createBullet(enemyCurrentPosition, sf::Vector2f(200, 350));
        }
        else {
            // Dragon uses flame
            if (flameAnimator) {
                flameAnimator->restart();
                flameAnimator->switchAnimation("flame");
            }
            // Запускаем анимацию пламени
            isFlameAnimPlaying = true;

            // Сразу включаем красный эффект героя на время анимации,
            // чтобы он был красным в процессе проигрывания пламени.
            // Длительность анимации в resetGame была задана как 1.5f.
            isHeroHitEffectActive = true;
            heroHitEffectTime = 1.5f; // остаётся красным пока идёт пламя
        }
    }

    inputText = "";
    uiManager.setAnswer(inputText);
}

void Game::handleSwordHit() {
    if (currentTargetEnemy != nullptr) {
        isHitEffectActive = true;
        hitEffectTime = 0.3f;

        hero->attackTarget(currentTargetEnemy);

        if (!currentTargetEnemy->isAlive()) {
            int expGained = currentTargetEnemy->getExperienceReward();
            hero->gainExperience(expGained);

            if (hero->getExperience() > highScore) {
                highScore = hero->getExperience();
                saveHighScore();
            }

            if (isCurrentEnemyTroll()) {
                // Troll dies immediately
                nextEnemy();
            }
            else {
                // Dragon turns around and flies away
                enemyState = EnemyState::LEAVING;
                enemyFacingRight = true; // Face right when leaving
            }
        }
        else {
            currentTargetEnemy->generateNewQuestion();
            uiManager.setQuestion(currentTargetEnemy->getQuestion());
        }
        currentTargetEnemy = nullptr;
    }
}

void Game::handleEnemyBulletHit() {
    if (currentEnemyIndex < enemies.size()) {
        Enemy* currentEnemy = enemies[currentEnemyIndex].get();
        currentEnemy->attackTarget(hero.get());
        currentEnemy->generateNewQuestion();
        uiManager.setQuestion(currentEnemy->getQuestion());
        enemyBulletSystem.clear();
        isHeroHitEffectActive = true;
        heroHitEffectTime = 0.3f;
    }
}

void Game::nextEnemy() {
    currentEnemyIndex++;
    currentTargetEnemy = nullptr;
    isHitEffectActive = false;
    isSwordFlying = false;
    enemyBulletSystem.clear();
    enemyFacingRight = false;

    if (currentEnemyIndex < enemies.size()) {
        startEnemyEntrance();
        uiManager.updateEnemyHealth(*enemies[currentEnemyIndex]);
        initGameObjects();
    }
    else {
        enemyState = EnemyState::DEAD;
    }
}

void Game::loadHighScore() {
    std::ifstream file("../assets/record/highscore.txt");
    if (file.is_open()) {
        file >> highScore;
        file.close();
    }
}

void Game::saveHighScore() {
    std::ofstream file("../assets/record/highscore.txt");
    if (file.is_open()) {
        file << highScore;
        file.close();
    }
}

int main() {
    Game game;
    game.run();
    return 0;
}
