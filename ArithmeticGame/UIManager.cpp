// UIManager.cpp
#include "UIManager.h"
#include "Hero.h"
#include "Enemy.h"
#include <sstream>
#include <iostream>
#include <algorithm>

UIManager::UIManager()
    : damageEffectTime(0.0f), showDamage(false),
    textArea(0, 0, 800, 200),
    fullQuestion(), displayedQuestion(),
    questionRevealElapsed(0.0f), questionRevealSpeed(28.0f), questionRevealing(false),
    fullAnswer(), displayedAnswer(),
    answerRevealElapsed(0.0f), answerRevealSpeed(200.0f), answerRevealing(false),
    questionCharSize(22), answerCharSize(22),
    lineSpacing(6.0f),
    questionColor(sf::Color(255, 255, 255)), // тЄмный цвет дл€ свитка
    answerColor(sf::Color(255, 255, 255))
{
}

bool UIManager::loadFont(const std::string& fontPath) {
    if (!font.loadFromFile(fontPath)) {
        if (!font.loadFromFile("arial.ttf")) {
            std::cout << "Failed to load font!" << std::endl;
            return false;
        }
    }
    return true;
}

void UIManager::initializeUI() {
    createHealthBars();
    createTextDisplays();
    createDamageEffect();

    // default textArea (потом перезапишетс€ Game::setTextArea)
    textArea = sf::FloatRect(200, 430, 400, 120);
}

void UIManager::createHealthBars() {
    heroHealthBar = std::make_unique<HealthBar>(
        sf::Vector2f(400, 35), sf::Color(100, 100, 100), sf::Color::Green, font
    );
    heroHealthBar->setPosition(sf::Vector2f(200, 70));

    enemyHealthBar = std::make_unique<HealthBar>(
        sf::Vector2f(180, 20), sf::Color(100, 100, 100), sf::Color::Red, font
    );
    enemyHealthBar->setPosition(sf::Vector2f(510, 270));
}

void UIManager::createTextDisplays() {
    // ќставл€ем score/highscore и gameStatus как ранее делали
    scoreText = std::make_unique<TextDisplay>(font, 24, sf::Color::White, sf::Vector2f(20, 10), false);
    scoreText->setString("Score: 0");

    highScoreText = std::make_unique<TextDisplay>(font, 24, sf::Color::Yellow, sf::Vector2f(20, 40), false);
    highScoreText->setString("High Score: 0");

    gameStatusText = std::make_unique<TextDisplay>(font, 36, sf::Color::Red, sf::Vector2f(400, 200), true);

    // ¬опрос/ответ теперь управл€ютс€ напр€мую (fullQuestion / displayedQuestion)
    fullQuestion.clear();
    displayedQuestion.clear();
    fullAnswer.clear();
    displayedAnswer.clear();
}

void UIManager::createDamageEffect() {
    damageEffect.setSize(sf::Vector2f(800, 600));
    damageEffect.setFillColor(sf::Color(255, 0, 0, 0));
}

void UIManager::update(float deltaTime) {
    // damage effect
    if (showDamage && damageEffectTime > 0.0f) {
        damageEffectTime -= deltaTime;
        int alpha = static_cast<int>(damageEffectTime * 170);
        alpha = std::max(0, std::min(255, alpha));
        damageEffect.setFillColor(sf::Color(255, 0, 0, alpha));

        if (damageEffectTime <= 0.0f) {
            showDamage = false;
        }
    }

    // јнимаци€ показа вопроса
    if (questionRevealing) {
        questionRevealElapsed += deltaTime;
        int charsToShow = static_cast<int>(questionRevealElapsed * questionRevealSpeed);
        if (charsToShow >= static_cast<int>(fullQuestion.size())) {
            displayedQuestion = fullQuestion;
            questionRevealing = false;
        }
        else {
            displayedQuestion = fullQuestion.substr(0, charsToShow);
        }
    }

    // јнимаци€ показа ответа (если включена)
    if (answerRevealing) {
        answerRevealElapsed += deltaTime;
        int charsToShow = static_cast<int>(answerRevealElapsed * answerRevealSpeed);
        if (charsToShow >= static_cast<int>(fullAnswer.size())) {
            displayedAnswer = fullAnswer;
            answerRevealing = false;
        }
        else {
            displayedAnswer = fullAnswer.substr(0, charsToShow);
        }
    }

    // обновление прочих UI (если нужны)
}

void UIManager::draw(sf::RenderWindow& window) const {
    if (heroHealthBar) heroHealthBar->draw(window);
    if (enemyHealthBar) enemyHealthBar->draw(window);

    if (scoreText) scoreText->draw(window);
    if (highScoreText) highScoreText->draw(window);
    if (gameStatusText) gameStatusText->draw(window);

    // –исуем текст вопроса / ответа внутри textArea
    // –азделим область: верхн€€ часть Ч вопрос, нижн€€ Ч ответ (настройка: 60% / 40%)
    float questionPortion = 0.60f;
    sf::FloatRect qArea(textArea.left, textArea.top, textArea.width, textArea.height * questionPortion);
    sf::FloatRect aArea(textArea.left, textArea.top + qArea.height, textArea.width, textArea.height - qArea.height);

    // draw question
    const_cast<UIManager*>(this)->drawWrappedCenteredText(window, font, displayedQuestion, questionCharSize, questionColor, qArea, lineSpacing);
    // draw answer
    const_cast<UIManager*>(this)->drawWrappedCenteredText(window, font, displayedAnswer, answerCharSize, answerColor, aArea, lineSpacing);

    if (showDamage) {
        window.draw(damageEffect);
    }
}

// ќбновление полосок здоровь€
void UIManager::updateHeroHealth(const Hero& hero) {
    if (heroHealthBar) heroHealthBar->update(hero.getHealth(), hero.getMaxHealth(), hero.getName());
}

void UIManager::updateEnemyHealth(const Enemy& enemy) {
    if (enemyHealthBar) enemyHealthBar->update(enemy.getHealth(), enemy.getMaxHealth(), enemy.getName());
}

void UIManager::updateExperience(int currentScore, int highScore) {
    std::stringstream scoreStr, highStr;
    scoreStr << "Score: " << currentScore;
    highStr << "High Score: " << highScore;

    if (scoreText) scoreText->setString(scoreStr.str());
    if (highScoreText) highScoreText->setString(highStr.str());
}

// ”становка вопроса: запускает анимацию печати
void UIManager::setQuestion(const std::string& question) {
    fullQuestion = question;
    displayedQuestion.clear();
    questionRevealElapsed = 0.0f;
    questionRevealing = true;
}

// ”становка ответа: если instant==true Ч показываем сразу (дл€ ввода с клавиатуры)
void UIManager::setAnswer(const std::string& answer, bool instant) {
    fullAnswer = answer;
    if (instant) {
        displayedAnswer = fullAnswer;
        answerRevealing = false;
    }
    else {
        displayedAnswer.clear();
        answerRevealElapsed = 0.0f;
        answerRevealing = true;
    }
}

void UIManager::showGameOver(bool victory) {
    if (gameStatusText) {
        gameStatusText->setString(victory ? "Victory! Press R to restart" : "Game Over! Press R to restart");
    }
}

void UIManager::hideGameOver() {
    if (gameStatusText) {
        gameStatusText->setString("");
    }
}

void UIManager::showDamageEffect() {
    showDamage = true;
    damageEffectTime = 1.5f;
    damageEffect.setFillColor(sf::Color(255, 0, 0, 255));
}

// ”становить область дл€ текста (внутри свитка)
void UIManager::setTextArea(const sf::FloatRect& area) {
    textArea = area;
}

// ¬раппер: разбивает строку на строки по словам с учЄтом максимальной ширины
std::vector<std::string> UIManager::wrapString(const std::string& input,
    const sf::Font& font,
    unsigned int charSize,
    float maxWidth) {
    std::istringstream iss(input);
    std::string word;
    std::string line;
    std::vector<std::string> lines;
    sf::Text tmp("", font, charSize);

    while (iss >> word) {
        std::string candidate = line.empty() ? word : line + " " + word;
        tmp.setString(candidate);
        if (tmp.getLocalBounds().width <= maxWidth) {
            line = candidate;
        }
        else {
            if (!line.empty()) {
                lines.push_back(line);
            }
            // ≈сли одно слово длиннее ширины Ч разрезаем по символам
            tmp.setString(word);
            if (tmp.getLocalBounds().width <= maxWidth) {
                line = word;
            }
            else {
                std::string part;
                for (char c : word) {
                    part.push_back(c);
                    tmp.setString(part);
                    if (tmp.getLocalBounds().width > maxWidth) {
                        // убираем последний символ
                        part.pop_back();
                        if (!part.empty()) lines.push_back(part);
                        part.clear();
                        part.push_back(c);
                    }
                }
                line = part;
            }
        }
    }
    if (!line.empty()) lines.push_back(line);
    if (lines.empty()) lines.push_back(""); // чтобы не было нулевых строк
    return lines;
}

// –исует многострочный текст, выровненный по центру внутри area
void UIManager::drawWrappedCenteredText(sf::RenderWindow& window,
    const sf::Font& font,
    const std::string& text,
    unsigned int charSize,
    const sf::Color& color,
    const sf::FloatRect& area,
    float lineSpacing) const
{
    // ≈сли текст пуст Ч ничего не рисуем
    if (text.empty()) return;

    // 1) –азобьЄм по строкам (wrap) с учЄтом max width = area.width
    std::vector<std::string> lines = wrapString(text, font, charSize, area.width);

    // 2) ƒл€ каждой строки вычислим высоту и суммарную высоту блока
    sf::Text tmp("", font, charSize);
    tmp.setFillColor(color);
    float totalHeight = 0.0f;
    std::vector<float> heights;
    for (const auto& ln : lines) {
        tmp.setString(ln);
        sf::FloatRect b = tmp.getLocalBounds();
        float h = b.height;
        heights.push_back(h);
        totalHeight += h;
    }
    if (!lines.empty()) totalHeight += lineSpacing * (lines.size() - 1);

    // 3) ¬ерхн€€ Y так, чтобы блок был по вертикали в центре area
    float y = area.top + (area.height - totalHeight) * 0.5f;

    // 4) –исуем строки по одной, центриру€ по горизонтали
    for (size_t i = 0; i < lines.size(); ++i) {
        tmp.setString(lines[i]);
        sf::FloatRect b = tmp.getLocalBounds();
        // origin в центр текста
        tmp.setOrigin(b.left + b.width * 0.5f, b.top + b.height * 0.5f);
        float cx = area.left + area.width * 0.5f;
        float cy = y + heights[i] * 0.5f;
        tmp.setPosition(cx, cy);
        window.draw(tmp);

        y += heights[i] + lineSpacing;
    }
}
