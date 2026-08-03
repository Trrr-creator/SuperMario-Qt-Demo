#include "Coin.h"
#include "SpriteRenderer.h"
#include <QPainter>
#include <QtMath>

Coin::Coin(int x, int y)
    : m_x(x)
    , m_y(y)
    , m_startY(y)
    , m_collected(false)
    , m_active(true)
    , m_fromBlock(false)
    , m_velocityY(0)
    , m_time(0)
{
}

void Coin::update()
{
    if (m_collected) return;

    m_time++;

    if (m_fromBlock) {
        m_velocityY += 0.5;
        m_y += static_cast<int>(m_velocityY);

        if (m_y > m_startY + 64) {
            m_collected = true;
            m_active = false;
        }
    }
}

void Coin::draw(QPainter *painter, int cameraX) const
{
    if (m_collected) return;

    int drawX = m_x - cameraX;
    int drawY = m_y;

    SpriteRenderer::instance().drawCoin(painter, drawX, drawY, m_time);
}

QRect Coin::rect() const
{
    return QRect(m_x, m_y, SIZE, SIZE);
}

bool Coin::isCollected() const
{
    return m_collected;
}

void Coin::collect()
{
    m_collected = true;
    m_active = false;
}

void Coin::spawnFromBlock(int x, int y)
{
    m_x = x;
    m_y = y;
    m_startY = y;
    m_fromBlock = true;
    m_velocityY = -8;
    m_active = true;
    m_collected = false;
    m_time = 0;
}

bool Coin::isFromBlock() const
{
    return m_fromBlock;
}

bool Coin::isActive() const
{
    return m_active;
}