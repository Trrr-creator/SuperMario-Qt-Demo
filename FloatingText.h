#pragma once

#include <QString>

class QPainter;

class FloatingText
{
public:
    FloatingText(int x, int y, const QString &text);

    void update();
    void draw(QPainter *painter, int cameraX) const;

    bool isActive() const;

private:
    int m_x;
    int m_y;
    int m_startY;
    QString m_text;
    int m_life;
    int m_maxLife;
    bool m_active;
};