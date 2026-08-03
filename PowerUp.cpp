#include "PowerUp.h"
#include "TileMap.h"
#include "SpriteRenderer.h"
#include <QPainter>

PowerUp::PowerUp(int x, int y)
    : m_x(x)
    , m_y(y)
    , m_startY(y)
    , m_width(32)
    , m_height(32)
    , m_velocityX(0)
    , m_velocityY(0)
    , m_active(true)
    , m_emerging(true)
    , m_emergeTimer(EMERGE_DURATION)
{
}

PowerUp::~PowerUp()
{
}

void PowerUp::update(const TileMap &tileMap)
{
    if (!m_active) return;

    if (m_emerging) {
        m_emergeTimer--;
        m_y = m_startY + static_cast<int>((1.0 - m_emergeTimer / static_cast<double>(EMERGE_DURATION)) * TILE_SIZE);
        if (m_emergeTimer <= 0) {
            m_emerging = false;
            m_y = m_startY - TILE_SIZE;
        }
        return;
    }

    m_velocityY += GRAVITY;
    m_y += static_cast<int>(m_velocityY);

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

QRect PowerUp::rect() const
{
    return QRect(m_x, m_y, m_width, m_height);
}

bool PowerUp::isActive() const
{
    return m_active;
}

void PowerUp::activate()
{
    m_active = true;
}

void PowerUp::deactivate()
{
    m_active = false;
}

// SuperMushroom 实现

SuperMushroom::SuperMushroom(int x, int y)
    : PowerUp(x, y)
{
    m_velocityX = SPEED;
}

void SuperMushroom::update(const TileMap &tileMap)
{
    if (!m_active) return;

    if (m_emerging) {
        m_emergeTimer--;
        m_y = m_startY + static_cast<int>((1.0 - m_emergeTimer / static_cast<double>(EMERGE_DURATION)) * TILE_SIZE);
        if (m_emergeTimer <= 0) {
            m_emerging = false;
            m_y = m_startY - TILE_SIZE;
        }
        return;
    }

    m_x += static_cast<int>(m_velocityX);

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

    m_velocityY += GRAVITY;
    m_y += static_cast<int>(m_velocityY);

    int feetY = m_y + m_height;
    int footRow = feetY / TILE_SIZE;
    leftCol = m_x / TILE_SIZE;
    rightCol = (m_x + m_width - 1) / TILE_SIZE;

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

void SuperMushroom::draw(QPainter *painter, int cameraX)
{
    if (!m_active) return;

    int drawX = m_x - cameraX;
    int drawY = m_y;

    SpriteRenderer::instance().drawSuperMushroom(painter, drawX, drawY);
}