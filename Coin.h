#pragma once

#include <QRect>

class QPainter;

class Coin
{
public:
    Coin(int x, int y);

    void update();
    void draw(QPainter *painter, int cameraX) const;

    QRect rect() const;
    bool isCollected() const;
    void collect();

    void spawnFromBlock(int x, int y);
    bool isFromBlock() const;
    bool isActive() const;

private:
    int m_x;
    int m_y;
    int m_startY;
    bool m_collected;
    bool m_active;
    bool m_fromBlock;
    double m_velocityY;
    int m_time;
    static constexpr int SIZE = 24;
};