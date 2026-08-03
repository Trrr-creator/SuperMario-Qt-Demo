#pragma once

#include <QColor>

class QPainter;

class SpriteRenderer
{
public:
    static SpriteRenderer &instance();

    void init();

    QColor getColor(int index) const;

    void drawSprite(QPainter *painter, int x, int y, const int *data, int width, int height, int pixelSize = 2, bool flipX = false);

    void drawSmallMario(QPainter *painter, int x, int y, int frame, bool flipX = false);
    void drawSmallMarioJump(QPainter *painter, int x, int y, bool flipX = false);

    void drawBigMario(QPainter *painter, int x, int y, int frame, bool flipX = false);
    void drawBigMarioJump(QPainter *painter, int x, int y, bool flipX = false);

    void drawGoomba(QPainter *painter, int x, int y, int frame);
    void drawGoombaStomp(QPainter *painter, int x, int y);

    void drawCoin(QPainter *painter, int x, int y, int time);

    void drawSuperMushroom(QPainter *painter, int x, int y);

    void drawGroundTile(QPainter *painter, int x, int y);
    void drawQuestionTile(QPainter *painter, int x, int y, int time);
    void drawHardTile(QPainter *painter, int x, int y);
    void drawPipeTile(QPainter *painter, int x, int y, int type);

private:
    SpriteRenderer();

    QColor m_palette[16];

    static const int SMALL_MARIO_STAND[16][16];
    static const int SMALL_MARIO_WALK1[16][16];
    static const int SMALL_MARIO_WALK2[16][16];
    static const int SMALL_MARIO_JUMP[16][16];

    static const int BIG_MARIO_STAND[32][16];
    static const int BIG_MARIO_WALK1[32][16];
    static const int BIG_MARIO_WALK2[32][16];
    static const int BIG_MARIO_JUMP[32][16];

    static const int GOOMBA_WALK1[16][16];
    static const int GOOMBA_WALK2[16][16];
    static const int GOOMBA_STOMP[8][16];

    static const int COIN_1[16][16];
    static const int COIN_2[16][16];
    static const int COIN_3[16][16];

    static const int SUPER_MUSHROOM[16][16];
};