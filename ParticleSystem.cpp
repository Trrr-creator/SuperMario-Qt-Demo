#include "ParticleSystem.h"
#include <QPainter>
#include <QRandomGenerator>

ParticleSystem::ParticleSystem()
{
}

ParticleSystem &ParticleSystem::instance()
{
    static ParticleSystem inst;
    return inst;
}

void ParticleSystem::update()
{
    for (int i = m_particles.size() - 1; i >= 0; --i) {
        Particle &p = m_particles[i];
        p.x += p.velocityX;
        p.y += p.velocityY;
        p.velocityY += 0.2;
        p.life--;

        if (p.life <= 0) {
            m_particles.removeAt(i);
        }
    }
}

void ParticleSystem::draw(QPainter *painter, int cameraX)
{
    painter->setPen(Qt::NoPen);
    for (const Particle &p : m_particles) {
        int alpha = (p.life * 255) / p.maxLife;
        QColor color = p.color;
        color.setAlpha(qBound(0, alpha, 255));
        painter->setBrush(color);
        painter->drawRect(static_cast<int>(p.x) - cameraX, static_cast<int>(p.y), p.size, p.size);
    }
}

void ParticleSystem::addStompEffect(int x, int y)
{
    auto *rng = QRandomGenerator::global();
    for (int i = 0; i < 5; ++i) {
        Particle p;
        p.x = x + rng->bounded(16);
        p.y = y + rng->bounded(8);
        p.velocityX = (rng->bounded(60) - 30) / 10.0;
        p.velocityY = -(rng->bounded(40) + 10) / 10.0;
        p.life = 20 + rng->bounded(10);
        p.maxLife = p.life;
        p.color = QColor(255, 255, 100);
        p.size = 3;
        m_particles.append(p);
    }
}

void ParticleSystem::addBumpEffect(int x, int y)
{
    auto *rng = QRandomGenerator::global();
    for (int i = 0; i < 4; ++i) {
        Particle p;
        p.x = x + (i % 2) * 16;
        p.y = y + (i / 2) * 16;
        p.velocityX = (i % 2 == 0 ? -1 : 1) * (2.0 + rng->bounded(20) / 10.0);
        p.velocityY = -(2.0 + rng->bounded(20) / 10.0);
        p.life = 25 + rng->bounded(10);
        p.maxLife = p.life;
        p.color = QColor(0xC8, 0x4C, 0x0C);
        p.size = 6;
        m_particles.append(p);
    }
}

void ParticleSystem::addCoinEffect(int x, int y)
{
    auto *rng = QRandomGenerator::global();
    for (int i = 0; i < 4; ++i) {
        Particle p;
        p.x = x + 8 + rng->bounded(16);
        p.y = y + 8 + rng->bounded(16);
        p.velocityX = (rng->bounded(40) - 20) / 10.0;
        p.velocityY = -(rng->bounded(30) + 5) / 10.0;
        p.life = 15 + rng->bounded(10);
        p.maxLife = p.life;
        p.color = QColor(255, 215, 0);
        p.size = 2;
        m_particles.append(p);
    }
}