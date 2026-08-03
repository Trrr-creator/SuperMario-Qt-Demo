#include "GameEngine.h"
#include "GameWindow.h"
#include "ParticleSystem.h"
#include <QDebug>
#include <QRandomGenerator>

GameEngine::GameEngine(GameWindow *window, QObject *parent)
    : QObject(parent)
    , m_window(window)
    , m_timer(new QTimer(this))
    , m_cameraX(0)
    , m_score(0)
    , m_lives(INITIAL_LIVES)
    , m_time(INITIAL_TIME)
    , m_timeCounter(0)
    , m_gameState(Title)
    , m_flagX(0)
    , m_flagY(0)
    , m_flagReached(false)
    , m_levelClearTimer(0)
    , m_dyingTimer(0)
    , m_walkTimer(0)
    , m_jumpPressed(false)
    , m_shakeTimer(0)
    , m_shakeX(0)
    , m_shakeY(0)
{
    connect(m_timer, &QTimer::timeout, this, &GameEngine::onTimerTimeout);
    m_timer->start(16);
}

GameEngine::~GameEngine()
{
    m_timer->stop();
    qDeleteAll(m_enemies);
    qDeleteAll(m_powerUps);
}

void GameEngine::handleKeyPress(int key)
{
    m_keys.insert(key);

    if (m_gameState == Title && (key == Qt::Key_Return || key == Qt::Key_Enter)) {
        startGame();
    }

    if (m_gameState == GameOver && (key == Qt::Key_Return || key == Qt::Key_Enter)) {
        restartGame();
    }

    if ((m_gameState == Playing || m_gameState == Paused) && (key == Qt::Key_P || key == Qt::Key_Escape)) {
        if (m_gameState == Playing) {
            m_gameState = Paused;
        } else {
            m_gameState = Playing;
        }
    }
}

void GameEngine::handleKeyRelease(int key)
{
    m_keys.remove(key);
}

const Player &GameEngine::player() const { return m_player; }
const TileMap &GameEngine::tileMap() const { return m_tileMap; }
int GameEngine::cameraX() const { return static_cast<int>(m_cameraX); }
const QVector<Enemy*> &GameEngine::enemies() const { return m_enemies; }
const QVector<Coin> &GameEngine::coins() const { return m_coins; }
const QVector<FloatingText> &GameEngine::floatingTexts() const { return m_floatingTexts; }
const QVector<PowerUp*> &GameEngine::powerUps() const { return m_powerUps; }
int GameEngine::score() const { return m_score; }
int GameEngine::lives() const { return m_lives; }
int GameEngine::time() const { return m_time; }
GameState GameEngine::gameState() const { return m_gameState; }
int GameEngine::shakeX() const { return m_shakeX; }
int GameEngine::shakeY() const { return m_shakeY; }

void GameEngine::startGame()
{
    m_gameState = Playing;
    m_score = 0;
    m_lives = INITIAL_LIVES;
    m_time = INITIAL_TIME;
    m_timeCounter = 0;
    m_player.reset();
    m_cameraX = 0;
    m_flagReached = false;
    qDeleteAll(m_enemies);
    m_enemies.clear();
    m_coins.clear();
    m_powerUps.clear();
    m_floatingTexts.clear();
    initEnemies();
    initCoins();

    for (int col = 0; col < m_tileMap.mapWidth(); ++col) {
        for (int row = 0; row < m_tileMap.mapHeight(); ++row) {
            if (m_tileMap.getTile(col, row) == FLAG_POLE) {
                m_flagX = col * m_tileMap.tileSize();
                m_flagY = row * m_tileMap.tileSize();
            }
        }
    }
}

void GameEngine::restartGame()
{
    startGame();
}

void GameEngine::onTimerTimeout()
{
    tick();
    if (m_window) {
        m_window->update();
    }
}

void GameEngine::tick()
{
    switch (m_gameState) {
    case Title:
        break;

    case Paused:
        break;

    case Playing:
        m_player.setMoveLeft(m_keys.contains(Qt::Key_Left));
        m_player.setMoveRight(m_keys.contains(Qt::Key_Right));

        if (m_keys.contains(Qt::Key_Space) || m_keys.contains(Qt::Key_Up)) {
            if (!m_jumpPressed && m_player.onGround()) {
                m_jumpPressed = true;
            }
            m_player.jump();
        } else {
            m_jumpPressed = false;
        }

        m_player.update();

        checkHorizontalCollision();
        checkVerticalCollision();
        updateEnemies();
        updateCoins();
        updateFloatingTexts();
        updatePowerUps();
        ParticleSystem::instance().update();
        checkPlayerEnemyCollision();
        checkPlayerCoinCollision();
        checkPlayerPowerUpCollision();
        checkPlayerFlagCollision();
        checkFallDeath();
        updateTime();

        if (!m_flagReached) {
            double targetCameraX = m_player.x() - WINDOW_WIDTH / 3.0;
            m_cameraX += (targetCameraX - m_cameraX) * 0.1;
        }
        break;

    case Dying:
        updateDying();
        break;

    case LevelClear:
        updateLevelClear();
        break;

    case GameOver:
        break;
    }

    updateShake();

    int maxCameraX = m_tileMap.mapWidth() * m_tileMap.tileSize() - WINDOW_WIDTH;
    if (m_cameraX < 0) m_cameraX = 0;
    if (m_cameraX > maxCameraX) m_cameraX = maxCameraX;
}

void GameEngine::checkHorizontalCollision()
{
    if (m_flagReached) return;

    int tileSize = m_tileMap.tileSize();
    QRect pRect = m_player.rect();
    int leftCol = pRect.left() / tileSize;
    int rightCol = pRect.right() / tileSize;
    int topRow = pRect.top() / tileSize;
    int bottomRow = pRect.bottom() / tileSize;

    if (m_keys.contains(Qt::Key_Right)) {
        for (int row = topRow; row <= bottomRow; ++row) {
            if (m_tileMap.isSolid(rightCol, row)) {
                QRect tileRect = m_tileMap.getTileRect(rightCol, row);
                if (pRect.right() > tileRect.left() && pRect.left() < tileRect.right()) {
                    m_player.setX(tileRect.left() - m_player.width());
                    break;
                }
            }
        }
    }

    if (m_keys.contains(Qt::Key_Left)) {
        pRect = m_player.rect();
        leftCol = pRect.left() / tileSize;
        for (int row = topRow; row <= bottomRow; ++row) {
            if (m_tileMap.isSolid(leftCol, row)) {
                QRect tileRect = m_tileMap.getTileRect(leftCol, row);
                if (pRect.left() < tileRect.right() && pRect.right() > tileRect.left()) {
                    m_player.setX(tileRect.right());
                    break;
                }
            }
        }
    }
}

void GameEngine::checkVerticalCollision()
{
    if (m_flagReached) return;

    int tileSize = m_tileMap.tileSize();
    int px = m_player.x();
    int py = m_player.y();
    int pw = m_player.width();
    int ph = m_player.height();
    int leftCol = px / tileSize;
    int rightCol = (px + pw - 1) / tileSize;
    int feetY = py + ph;
    bool onGround = false;

    if (m_player.velocityY() >= 0) {
        int footRow = feetY / tileSize;
        for (int col = leftCol; col <= rightCol; ++col) {
            if (m_tileMap.isSolid(col, footRow)) {
                int tileTop = footRow * tileSize;
                if (feetY >= tileTop) {
                    m_player.setY(tileTop - ph);
                    m_player.setVelocityY(0);
                    onGround = true;
                    break;
                }
            }
        }
    }

    if (m_player.velocityY() < 0) {
        int headRow = py / tileSize;
        for (int col = leftCol; col <= rightCol; ++col) {
            if (m_tileMap.isSolid(col, headRow)) {
                int tileBottom = (headRow + 1) * tileSize;
                if (py < tileBottom) {
                    m_player.setY(tileBottom);
                    m_player.setVelocityY(0);

                    int tileType = m_tileMap.getTile(col, headRow);
                    if (tileType == TILE_QUESTION) {
                        m_tileMap.setTile(col, headRow, TILE_HARD);
                        ParticleSystem::instance().addBumpEffect(col * tileSize, tileBottom - tileSize);

                        int random = QRandomGenerator::global()->bounded(100);
                        if (random < 70) {
                            Coin newCoin(col * tileSize, tileBottom - tileSize);
                            newCoin.spawnFromBlock(col * tileSize, tileBottom - tileSize);
                            m_coins.append(newCoin);
                            m_score += 200;
                            m_floatingTexts.append(FloatingText(col * tileSize, tileBottom - tileSize - 20, "+200"));
                        } else {
                            SuperMushroom *mushroom = new SuperMushroom(col * tileSize, tileBottom);
                            mushroom->activate();
                            m_powerUps.append(mushroom);
                        }
                    }
                    break;
                }
            }
        }
    }

    m_player.setOnGround(onGround);
}

void GameEngine::checkFallDeath()
{
    int mapPixelHeight = m_tileMap.mapHeight() * m_tileMap.tileSize();
    if (m_player.y() > mapPixelHeight) {
        m_lives--;
        m_shakeTimer = SHAKE_DURATION;
        if (m_lives <= 0) {
            m_gameState = GameOver;
        } else {
            m_gameState = Dying;
            m_dyingTimer = DYING_DURATION;
            m_player.setVelocityY(-10);
        }
    }
}

void GameEngine::initEnemies()
{
    auto spawnPoints = m_tileMap.getEnemySpawnPoints();
    for (const auto &point : spawnPoints) {
        m_enemies.append(new Goomba(point.first, point.second - 32));
    }
}

void GameEngine::initCoins()
{
    auto positions = m_tileMap.getCoinPositions();
    for (const auto &pos : positions) {
        m_coins.append(Coin(pos.first, pos.second));
    }
}

void GameEngine::updateEnemies()
{
    int camX = static_cast<int>(m_cameraX);
    int screenLeft = camX - 100;
    int screenRight = camX + WINDOW_WIDTH + 100;

    for (Enemy *enemy : m_enemies) {
        if (!enemy->isAlive()) continue;
        if (enemy->rect().right() >= screenLeft && enemy->rect().left() <= screenRight) {
            enemy->update(m_tileMap);
        }
    }
}

void GameEngine::updateCoins()
{
    for (auto &coin : m_coins) {
        if (!coin.isCollected()) {
            coin.update();
        }
    }
}

void GameEngine::updateFloatingTexts()
{
    for (auto &text : m_floatingTexts) {
        text.update();
    }
}

void GameEngine::updatePowerUps()
{
    for (PowerUp *powerUp : m_powerUps) {
        if (powerUp->isActive()) {
            powerUp->update(m_tileMap);
        }
    }
}

void GameEngine::updateShake()
{
    if (m_shakeTimer > 0) {
        m_shakeTimer--;
        m_shakeX = QRandomGenerator::global()->bounded(11) - 5;
        m_shakeY = QRandomGenerator::global()->bounded(11) - 5;
    } else {
        m_shakeX = 0;
        m_shakeY = 0;
    }
}

void GameEngine::checkPlayerEnemyCollision()
{
    if (m_player.isInvincible()) return;

    QRect pRect = m_player.rect();

    for (Enemy *enemy : m_enemies) {
        if (!enemy->isAlive() || enemy->isDying()) continue;

        QRect eRect = enemy->rect();

        if (pRect.intersects(eRect)) {
            if (m_player.velocityY() > 0 && pRect.bottom() <= eRect.top() + 16) {
                static_cast<Goomba*>(enemy)->stomp();
                m_player.setVelocityY(-10);
                m_score += 100;
                ParticleSystem::instance().addStompEffect(enemy->rect().center().x(), enemy->rect().top());
            } else {
                if (m_player.isBig()) {
                    m_player.hurt();
                } else {
                    m_lives--;
                    m_shakeTimer = SHAKE_DURATION;
                    if (m_lives <= 0) {
                        m_gameState = GameOver;
                    } else {
                        m_gameState = Dying;
                        m_dyingTimer = DYING_DURATION;
                        m_player.setVelocityY(-10);
                    }
                }
            }
        }
    }
}

void GameEngine::checkPlayerCoinCollision()
{
    QRect pRect = m_player.rect();

    for (auto &coin : m_coins) {
        if (coin.isCollected()) continue;

        if (!coin.isFromBlock() && pRect.intersects(coin.rect())) {
            coin.collect();
            m_score += 100;
            ParticleSystem::instance().addCoinEffect(coin.rect().center().x(), coin.rect().center().y());
        }
    }
}

void GameEngine::checkPlayerPowerUpCollision()
{
    QRect pRect = m_player.rect();

    for (PowerUp *powerUp : m_powerUps) {
        if (!powerUp->isActive()) continue;

        if (pRect.intersects(powerUp->rect())) {
            m_player.grow();
            powerUp->deactivate();
            m_score += 1000;
            m_floatingTexts.append(FloatingText(m_player.x(), m_player.y() - 30, "+1000"));
        }
    }
}

void GameEngine::checkPlayerFlagCollision()
{
    if (m_flagReached) return;

    int px = m_player.x();
    int py = m_player.y();
    int pw = m_player.width();
    int ph = m_player.height();

    if (px + pw >= m_flagX && px <= m_flagX + 4 &&
        py + ph >= m_flagY && py <= m_flagY + 10 * m_tileMap.tileSize()) {
        m_flagReached = true;
        m_gameState = LevelClear;
        m_levelClearTimer = 0;
        m_walkTimer = LEVEL_CLEAR_WALK_DURATION;
        m_player.setX(m_flagX - pw);
        m_player.setVelocityY(0);
        m_score += m_time * 50;
    }
}

void GameEngine::updateDying()
{
    m_dyingTimer--;
    m_player.update();

    if (m_dyingTimer <= 0) {
        m_player.reset();
        m_cameraX = 0;
        m_time = INITIAL_TIME;
        m_timeCounter = 0;
        m_gameState = Playing;
    }
}

void GameEngine::updateLevelClear()
{
    m_levelClearTimer++;

    if (m_walkTimer > LEVEL_CLEAR_WALK_DURATION - 90) {
        m_player.setY(m_player.y() + 3);
    } else if (m_walkTimer > 0) {
        m_player.setX(m_player.x() + 2);
        m_player.update();
    }

    m_walkTimer--;

    if (m_levelClearTimer >= LEVEL_CLEAR_WALK_DURATION + LEVEL_CLEAR_SHOW_DURATION) {
        m_gameState = Title;
    }
}

void GameEngine::updateTime()
{
    m_timeCounter++;
    if (m_timeCounter >= 60) {
        m_timeCounter = 0;
        m_time--;
        if (m_time <= 0) {
            m_time = 0;
            m_lives--;
            m_shakeTimer = SHAKE_DURATION;
            if (m_lives <= 0) {
                m_gameState = GameOver;
            } else {
                m_gameState = Dying;
                m_dyingTimer = DYING_DURATION;
                m_player.setVelocityY(-10);
            }
        }
    }
}