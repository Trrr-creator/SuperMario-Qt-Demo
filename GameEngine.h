#pragma once

#include <QObject>
#include <QTimer>
#include <QSet>
#include <QVector>
#include <QRandomGenerator>
#include "Player.h"
#include "TileMap.h"
#include "Enemy.h"
#include "Coin.h"
#include "FloatingText.h"
#include "PowerUp.h"

class GameWindow;

enum GameState {
    Title,
    Playing,
    Paused,
    Dying,
    LevelClear,
    GameOver
};

class GameEngine : public QObject
{
    Q_OBJECT

public:
    explicit GameEngine(GameWindow *window, QObject *parent = nullptr);
    ~GameEngine();

    void handleKeyPress(int key);
    void handleKeyRelease(int key);

    const Player &player() const;
    const TileMap &tileMap() const;
    int cameraX() const;
    const QVector<Enemy*> &enemies() const;
    const QVector<Coin> &coins() const;
    const QVector<FloatingText> &floatingTexts() const;
    const QVector<PowerUp*> &powerUps() const;
    int score() const;
    int lives() const;
    int time() const;
    GameState gameState() const;
    int shakeX() const;
    int shakeY() const;

    void startGame();
    void restartGame();

protected:
    void tick();

private slots:
    void onTimerTimeout();

private:
    void initEnemies();
    void initCoins();
    void updateEnemies();
    void updateCoins();
    void updateFloatingTexts();
    void updatePowerUps();
    void updateShake();
    void checkPlayerEnemyCollision();
    void checkPlayerCoinCollision();
    void checkPlayerPowerUpCollision();
    void checkPlayerFlagCollision();
    void checkHorizontalCollision();
    void checkVerticalCollision();
    void checkFallDeath();
    void updateDying();
    void updateLevelClear();
    void updateTime();

    GameWindow *m_window;
    QTimer *m_timer;
    Player m_player;
    TileMap m_tileMap;
    QSet<int> m_keys;
    QVector<Enemy*> m_enemies;
    QVector<Coin> m_coins;
    QVector<FloatingText> m_floatingTexts;
    QVector<PowerUp*> m_powerUps;
    double m_cameraX;
    int m_score;
    int m_lives;
    int m_time;
    int m_timeCounter;
    GameState m_gameState;

    int m_flagX;
    int m_flagY;
    bool m_flagReached;
    int m_levelClearTimer;
    int m_dyingTimer;
    int m_walkTimer;
    bool m_jumpPressed;

    int m_shakeTimer;
    int m_shakeX;
    int m_shakeY;

    static constexpr int WINDOW_WIDTH = 800;
    static constexpr int INITIAL_LIVES = 3;
    static constexpr int INITIAL_TIME = 300;
    static constexpr int DYING_DURATION = 90;
    static constexpr int LEVEL_CLEAR_WALK_DURATION = 120;
    static constexpr int LEVEL_CLEAR_SHOW_DURATION = 180;
    static constexpr int SHAKE_DURATION = 18;
};