#pragma once

#include <QObject>

class SoundManager : public QObject
{
    Q_OBJECT

public:
    static SoundManager &instance();

    void init();
    void cleanup();

    void playJump();
    void playCoin();
    void playStomp();
    void playBump();
    void playDeath();
    void playPowerUp();

private:
    SoundManager();
    ~SoundManager();

    bool m_initialized;
};