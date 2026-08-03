#include "SoundManager.h"
#include <QDebug>

SoundManager::SoundManager()
    : m_initialized(false)
{
}

SoundManager::~SoundManager()
{
    cleanup();
}

SoundManager &SoundManager::instance()
{
    static SoundManager inst;
    return inst;
}

void SoundManager::init()
{
    m_initialized = true;
    qInfo() << "SoundManager initialized (audio disabled for stability)";
}

void SoundManager::cleanup()
{
    m_initialized = false;
}

void SoundManager::playJump()
{
    // 音效已禁用，避免卡顿
}

void SoundManager::playCoin()
{
    // 音效已禁用，避免卡顿
}

void SoundManager::playStomp()
{
    // 音效已禁用，避免卡顿
}

void SoundManager::playBump()
{
    // 音效已禁用，避免卡顿
}

void SoundManager::playDeath()
{
    // 音效已禁用，避免卡顿
}

void SoundManager::playPowerUp()
{
    // 音效已禁用，避免卡顿
}