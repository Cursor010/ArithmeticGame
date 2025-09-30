// UIManager.h
#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "HealthBar.h" // если у вас есть такой заголовок
#include "TextDisplay.h" // если нужны другие элементы

class Hero;
class Enemy;

class UIManager {
public:
    UIManager();

    bool loadFont(const std::string& fontPath);
    void initializeUI();

    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;

    void updateHeroHealth(const Hero& hero);
    void updateEnemyHealth(const Enemy& enemy);
    void updateExperience(int currentScore, int highScore);

    // ќсновные интерфейсы дл€ вопроса/ответа
    // setAnswer(..., instant=true) Ч при вводе от клавиатуры используйте instant=true
    void setQuestion(const std::string& question);       // будет печататьс€ анимацией
    void setAnswer(const std::string& answer, bool instant = false); // по умолчанию Ч тоже можно анимировать

    void showGameOver(bool victory);
    void hideGameOver();

    void showDamageEffect();

    // ”становить область в которой будет рисоватьс€ текст (внутри scrollSprite)
    void setTextArea(const sf::FloatRect& area);

private:
    void createHealthBars();
    void createTextDisplays();
    void createDamageEffect();

    // вспомогательные функции
    static std::vector<std::string> wrapString(const std::string& input,
        const sf::Font& font,
        unsigned int charSize,
        float maxWidth);

    void drawWrappedCenteredText(sf::RenderWindow& window,
        const sf::Font& font,
        const std::string& text,
        unsigned int charSize,
        const sf::Color& color,
        const sf::FloatRect& area,
        float lineSpacing) const;

private:
    // —уществующие элементы UI
    sf::Font font;

    std::unique_ptr<HealthBar> heroHealthBar;
    std::unique_ptr<HealthBar> enemyHealthBar;
    std::unique_ptr<TextDisplay> scoreText;
    std::unique_ptr<TextDisplay> highScoreText;
    std::unique_ptr<TextDisplay> gameStatusText;

    // эффект урона
    sf::RectangleShape damageEffect;
    float damageEffectTime;
    bool showDamage;

    // —виток / текстова€ область
    sf::FloatRect textArea; // задаЄтс€ из Game (из размеров scrollSprite)

    // ѕолный текст и то, что показываетс€ сейчас (дл€ анимации)
    std::string fullQuestion;
    std::string displayedQuestion;
    float questionRevealElapsed; // врем€ с начала анимации
    float questionRevealSpeed;   // символов в секунду
    bool questionRevealing;

    std::string fullAnswer;
    std::string displayedAnswer;
    float answerRevealElapsed;
    float answerRevealSpeed;
    bool answerRevealing;

    // ¬изуальные параметры
    unsigned int questionCharSize;
    unsigned int answerCharSize;
    float lineSpacing;
    sf::Color questionColor;
    sf::Color answerColor;
};
