#include "Enemy.h"
#include "TileMap.h"
#include "SpriteRenderer.h"
#include <QPainter>

Enemy::Enemy(int x, int y)
    : m_x(x)
    , m_y(y)
    , m_width(32)
    , m_height(32)
    , m_velocityX(0)
    , m_velocityY(0)
    , m_isAlive(true)
    , m_isDying(false)
    , m_deathTimer(0)
    , m_walkFrame(0)
    , m_walkTimer(0)
{
}

Enemy::~Enemy()
{
}

void Enemy::update(const TileMap &tileMap)
{
    if (!m_isAlive) return;

    if (m_isDying) {
        m_deathTimer -= 16;
        if (m_deathTimer <= 0) {
            m_isAlive = false;
        }
        return;
    }

    // 重力
    m_velocityY += GRAVITY;
    m_y += static_cast<int>(m_velocityY);

    // 垂直碰撞
    int feetY = m_y + m_height;
    int footRow = feetY / TILE_SIZE;
    int leftCol = m_x / TILE_SIZE;
    int rightCol = (m_x + m_width - 1) / TILE_SIZE;

    for (int col = leftCol; col <= rightCol; ++col) {
        if (tileMap.isSolid(col, footRow)) {
            int tileTop = footRow * TILE_SIZE;
            if (feetY >= tileTop) {
                m_y = tileTop - m_height;
                m_velocityY = 0;
                break;
            }
        }
    }
}

QRect Enemy::rect() const
{
    return QRect(m_x, m_y, m_width, m_height);
}

bool Enemy::isAlive() const
{
    return m_isAlive;
}

bool Enemy::isDying() const
{
    return m_isDying;
}

void Enemy::setVelocityX(double vx)
{
    m_velocityX = vx;
}

void Enemy::reverseDirection()
{
    m_velocityX = -m_velocityX;
}

// Goomba 实现

Goomba::Goomba(int x, int y)
    : Enemy(x, y)
{
    m_velocityX = -SPEED;
}

void Goomba::update(const TileMap &tileMap)
{
    if (!m_isAlive) return;

    if (m_isDying) {
        m_deathTimer -= 16;
        if (m_deathTimer <= 0) {
            m_isAlive = false;
        }
        return;
    }

    // 行走动画
    m_walkTimer++;
    if (m_walkTimer >= 15) {
        m_walkTimer = 0;
        m_walkFrame = (m_walkFrame + 1) % 2;
    }

    // 悬崖检测
    int frontX = (m_velocityX > 0) ? (m_x + m_width) : (m_x - 1);
    int footY = m_y + m_height + 2;
    int frontCol = frontX / TILE_SIZE;
    int footRow = footY / TILE_SIZE;

    bool hasGround = tileMap.isSolid(frontCol, footRow);
    if (!hasGround) {
        m_velocityX = -m_velocityX;
    }

    // 水平移动
    m_x += static_cast<int>(m_velocityX);

    // 水平碰撞检测
    int leftCol = m_x / TILE_SIZE;
    int rightCol = (m_x + m_width - 1) / TILE_SIZE;
    int topRow = m_y / TILE_SIZE;
    int bottomRow = (m_y + m_height - 1) / TILE_SIZE;

    if (m_velocityX > 0) {
        for (int row = topRow; row <= bottomRow; ++row) {
            if (tileMap.isSolid(rightCol, row)) {
                m_x = rightCol * TILE_SIZE - m_width;
                m_velocityX = -SPEED;
                break;
            }
        }
    } else if (m_velocityX < 0) {
        for (int row = topRow; row <= bottomRow; ++row) {
            if (tileMap.isSolid(leftCol, row)) {
                m_x = (leftCol + 1) * TILE_SIZE;
                m_velocityX = SPEED;
                break;
            }
        }
    }

    // 重力
    m_velocityY += GRAVITY;
    m_y += static_cast<int>(m_velocityY);

    // 垂直碰撞
    int feetY = m_y + m_height;
    int footRow2 = feetY / TILE_SIZE;
    leftCol = m_x / TILE_SIZE;
    rightCol = (m_x + m_width - 1) / TILE_SIZE;

    for (int col = leftCol; col <= rightCol; ++col) {
        if (tileMap.isSolid(col, footRow2)) {
            int tileTop = footRow2 * TILE_SIZE;
            if (feetY >= tileTop) {
                m_y = tileTop - m_height;
                m_velocityY = 0;
                break;
            }
        }
    }
}

void Goomba::draw(QPainter *painter, int cameraX)
{
    if (!m_isAlive) return;

    int drawX = m_x - cameraX;
    int drawY = m_y;

    if (m_isDying) {
        SpriteRenderer::instance().drawGoombaStomp(painter, drawX, drawY);
    } else {
        SpriteRenderer::instance().drawGoomba(painter, drawX, drawY, m_walkFrame);
    }
}

void Goomba::stomp()
{
    m_isDying = true;
    m_deathTimer = DEATH_DURATION;
    m_height = STOMP_HEIGHT;
    m_velocityX = 0;
}