#pragma once

#include <QVector>
#include <QColor>

class QPainter;

struct Particle {
    double x;
    double y;
    double velocityX;
    double velocityY;
    int life;
    int maxLife;
    QColor color;
    int size;
};

class ParticleSystem
{
public:
    static ParticleSystem &instance();

    void update();
    void draw(QPainter *painter, int cameraX);

    void addStompEffect(int x, int y);
    void addBumpEffect(int x, int y);
    void addCoinEffect(int x, int y);

private:
    ParticleSystem();

    QVector<Particle> m_particles;
};