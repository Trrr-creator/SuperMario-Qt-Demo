#pragma once

#include <QVector>
#include <QRect>
#include <QPair>

class QPainter;

enum TileType {
    TILE_AIR = 0,
    TILE_GROUND = 1,
    TILE_QUESTION = 2,
    TILE_HARD = 3,
    PIPE_TOP_LEFT = 4,
    PIPE_TOP_RIGHT = 5,
    PIPE_BOTTOM_LEFT = 6,
    PIPE_BOTTOM_RIGHT = 7,
    ENEMY_SPAWN = 8,
    COIN_SPAWN = 9,
    FLAG_POLE = 10
};

class TileMap
{
public:
    TileMap();

    void draw(QPainter *painter, int cameraX);
    void drawFlag(QPainter *painter, int cameraX);
    int getTile(int col, int row) const;
    void setTile(int col, int row, int type);
    bool isSolid(int col, int row) const;

    int mapWidth() const;
    int mapHeight() const;
    int tileSize() const;

    QRect getTileRect(int col, int row) const;

    QVector<QPair<int, int>> getEnemySpawnPoints() const;
    QVector<QPair<int, int>> getCoinPositions() const;

private:
    void initTestLevel();

    QVector<QVector<int>> m_map;
    int m_tileSize;
    int m_mapWidth;
    int m_mapHeight;
};