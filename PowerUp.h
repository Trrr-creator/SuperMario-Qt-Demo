#pragma once

#include <QRect>

class QPainter;
class TileMap;

class PowerUp
{
public:
    PowerUp(int x, int y);
    virtual ~PowerUp();

    virtual void update(const TileMap &tileMap);
    virtual void draw(QPainter *painter, int cameraX) = 0;

    QRect rect() const;
    bool isActive() const;
    void activate();
    void deactivate();

protected:
    int m_x;
    int m_y;
    int m_startY;
    int m_width;
    int m_height;
    double m_velocityX;
    double m_velocityY;
    bool m_active;
    bool m_emerging;
    int m_emergeTimer;

    static constexpr double GRAVITY = 0.8;
    static constexpr int TILE_SIZE = 32;
    static constexpr int EMERGE_DURATION = 60;
};

class SuperMushroom : public PowerUp
{
public:
    SuperMushroom(int x, int y);

    void update(const TileMap &tileMap) override;
    void draw(QPainter *painter, int cameraX) override;

private:
    static constexpr double SPEED = 2.0;
};