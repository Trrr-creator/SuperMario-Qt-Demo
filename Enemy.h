#pragma once

#include <QRect>

class QPainter;
class TileMap;

class Enemy
{
public:
    Enemy(int x, int y);
    virtual ~Enemy();

    virtual void update(const TileMap &tileMap);
    virtual void draw(QPainter *painter, int cameraX) = 0;

    QRect rect() const;
    bool isAlive() const;
    bool isDying() const;

    void setVelocityX(double vx);
    void reverseDirection();

protected:
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    double m_velocityX;
    double m_velocityY;
    bool m_isAlive;
    bool m_isDying;
    int m_deathTimer;
    int m_walkFrame;
    int m_walkTimer;

    static constexpr double GRAVITY = 0.8;
    static constexpr int TILE_SIZE = 32;
};

class Goomba : public Enemy
{
public:
    Goomba(int x, int y);

    void update(const TileMap &tileMap) override;
    void draw(QPainter *painter, int cameraX) override;

    void stomp();

private:
    static constexpr double SPEED = 1.5;
    static constexpr int STOMP_HEIGHT = 16;
    static constexpr int DEATH_DURATION = 500;
};