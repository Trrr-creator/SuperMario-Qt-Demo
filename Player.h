#pragma once

#include <QRect>

class QPainter;

class Player
{
public:
    Player();

    void draw(QPainter *painter, int cameraX);
    void update();

    void setMoveLeft(bool pressed);
    void setMoveRight(bool pressed);
    void jump();

    QRect rect() const;
    bool onGround() const;

    int x() const;
    int y() const;
    int width() const;
    int height() const;
    double velocityY() const;

    void setX(int x);
    void setY(int y);
    void setVelocityY(double vy);
    void setOnGround(bool onGround);

    void reset();
    void grow();
    void hurt();
    bool isBig() const;
    bool isInvincible() const;

private:
    int m_x;
    int m_y;
    static constexpr int SMALL_WIDTH = 32;
    static constexpr int SMALL_HEIGHT = 32;
    static constexpr int BIG_WIDTH = 48;
    static constexpr int BIG_HEIGHT = 48;
    int m_currentWidth;
    int m_currentHeight;
    static constexpr int SPEED = 4;

    double m_velocityY;
    static constexpr double GRAVITY = 0.8;
    static constexpr double JUMP_FORCE = -14.0;
    bool m_isOnGround;

    bool m_moveLeft;
    bool m_moveRight;

    int m_drawWidth;
    int m_drawHeight;
    int m_squashFrames;
    static constexpr int SQUASH_DURATION = 12;

    bool m_isBig;
    int m_growTimer;
    int m_invincibleTimer;
    static constexpr int GROW_ANIMATION = 200;
    static constexpr int INVINCIBLE_DURATION = 60;

    int m_walkFrame;
    int m_walkTimer;
    bool m_facingRight;

    static constexpr int START_X = 100;
    static constexpr int START_Y = 500 - 32;
};