#include "FloatingText.h"
#include <QPainter>

FloatingText::FloatingText(int x, int y, const QString &text)
    : m_x(x)
    , m_y(y)
    , m_startY(y)
    , m_text(text)
    , m_life(60)
    , m_maxLife(60)
    , m_active(true)
{
}

void FloatingText::update()
{
    if (!m_active) return;

    m_life--;
    m_y -= 1;

    if (m_life <= 0) {
        m_active = false;
    }
}

void FloatingText::draw(QPainter *painter, int cameraX) const
{
    if (!m_active) return;

    int drawX = m_x - cameraX;
    int drawY = m_y;

    // 透明度随时间衰减
    int alpha = (m_life * 255) / m_maxLife;
    if (alpha > 255) alpha = 255;

    // 黑色阴影
    painter->setPen(QColor(0, 0, 0, alpha));
    painter->setFont(QFont("Arial", 14, QFont::Bold));
    painter->drawText(drawX + 1, drawY + 1, m_text);

    // 白色文字
    painter->setPen(QColor(255, 255, 255, alpha));
    painter->drawText(drawX, drawY, m_text);
}

bool FloatingText::isActive() const
{
    return m_active;
}