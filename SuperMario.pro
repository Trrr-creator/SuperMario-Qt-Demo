QT       += core gui widgets multimedia

TARGET = SuperMario
TEMPLATE = app

CONFIG += c++14

SOURCES += \
    main.cpp \
    GameWindow.cpp \
    GameEngine.cpp \
    Player.cpp \
    TileMap.cpp \
    Enemy.cpp \
    Coin.cpp \
    FloatingText.cpp \
    PowerUp.cpp \
    SpriteRenderer.cpp \
    SoundManager.cpp \
    ParticleSystem.cpp

HEADERS += \
    GameWindow.h \
    GameEngine.h \
    Player.h \
    TileMap.h \
    Enemy.h \
    Coin.h \
    FloatingText.h \
    PowerUp.h \
    SpriteRenderer.h \
    SoundManager.h \
    ParticleSystem.h
