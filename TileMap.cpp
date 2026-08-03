#include "TileMap.h"
#include "SpriteRenderer.h"
#include <QPainter>

TileMap::TileMap()
    : m_tileSize(32)
    , m_mapWidth(100)
    , m_mapHeight(19)
{
    initTestLevel();
}

void TileMap::draw(QPainter *painter, int cameraX)
{
    static int frameCounter = 0;
    frameCounter++;

    int startCol = cameraX / m_tileSize;
    int endCol = startCol + (800 / m_tileSize) + 2;

    if (startCol < 0) startCol = 0;
    if (endCol >= m_mapWidth) endCol = m_mapWidth - 1;

    for (int row = 0; row < m_mapHeight; ++row) {
        for (int col = startCol; col <= endCol; ++col) {
            int tileType = m_map[row][col];
            if (tileType == TILE_AIR || tileType == ENEMY_SPAWN || tileType == COIN_SPAWN) continue;

            int x = col * m_tileSize - cameraX;
            int y = row * m_tileSize;

            switch (tileType) {
            case TILE_GROUND:
                SpriteRenderer::instance().drawGroundTile(painter, x, y);
                break;

            case TILE_QUESTION:
                SpriteRenderer::instance().drawQuestionTile(painter, x, y, frameCounter);
                break;

            case TILE_HARD:
                SpriteRenderer::instance().drawHardTile(painter, x, y);
                break;

            case PIPE_TOP_LEFT:
            case PIPE_TOP_RIGHT:
            case PIPE_BOTTOM_LEFT:
            case PIPE_BOTTOM_RIGHT:
                SpriteRenderer::instance().drawPipeTile(painter, x, y, tileType);
                break;

            case FLAG_POLE:
                break;
            }
        }
    }
}

int TileMap::getTile(int col, int row) const
{
    if (col < 0 || col >= m_mapWidth || row < 0 || row >= m_mapHeight) {
        return TILE_AIR;
    }
    return m_map[row][col];
}

bool TileMap::isSolid(int col, int row) const
{
    int tile = getTile(col, row);
    return tile != TILE_AIR && tile != ENEMY_SPAWN && tile != COIN_SPAWN && tile != FLAG_POLE;
}

void TileMap::setTile(int col, int row, int type)
{
    if (col >= 0 && col < m_mapWidth && row >= 0 && row < m_mapHeight) {
        m_map[row][col] = type;
    }
}

int TileMap::mapWidth() const
{
    return m_mapWidth;
}

int TileMap::mapHeight() const
{
    return m_mapHeight;
}

int TileMap::tileSize() const
{
    return m_tileSize;
}

QRect TileMap::getTileRect(int col, int row) const
{
    return QRect(col * m_tileSize, row * m_tileSize, m_tileSize, m_tileSize);
}

QVector<QPair<int, int>> TileMap::getEnemySpawnPoints() const
{
    QVector<QPair<int, int>> spawnPoints;
    for (int row = 0; row < m_mapHeight; ++row) {
        for (int col = 0; col < m_mapWidth; ++col) {
            if (m_map[row][col] == ENEMY_SPAWN) {
                spawnPoints.append(qMakePair(col * m_tileSize, row * m_tileSize));
            }
        }
    }
    return spawnPoints;
}

QVector<QPair<int, int>> TileMap::getCoinPositions() const
{
    QVector<QPair<int, int>> positions;
    for (int row = 0; row < m_mapHeight; ++row) {
        for (int col = 0; col < m_mapWidth; ++col) {
            if (m_map[row][col] == COIN_SPAWN) {
                positions.append(qMakePair(col * m_tileSize, row * m_tileSize));
            }
        }
    }
    return positions;
}

void TileMap::drawFlag(QPainter *painter, int cameraX)
{
    int flagCol = -1;
    int flagRow = -1;
    for (int col = 0; col < m_mapWidth; ++col) {
        for (int row = 0; row < m_mapHeight; ++row) {
            if (m_map[row][col] == FLAG_POLE) {
                flagCol = col;
                flagRow = row;
                break;
            }
        }
        if (flagCol >= 0) break;
    }

    if (flagCol < 0) return;

    int x = flagCol * m_tileSize - cameraX + m_tileSize / 2;
    int groundY = 17 * m_tileSize;
    int poleTop = groundY - 10 * m_tileSize;

    painter->setPen(QPen(QColor("#00AA00"), 4));
    painter->drawLine(x, poleTop, x, groundY);

    QPolygon flag;
    flag << QPoint(x, poleTop)
         << QPoint(x - 20, poleTop + 15)
         << QPoint(x, poleTop + 30);
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor("#00CC00"));
    painter->drawPolygon(flag);
}

void TileMap::initTestLevel()
{
    m_map.resize(m_mapHeight);
    for (int row = 0; row < m_mapHeight; ++row) {
        m_map[row].resize(m_mapWidth);
        for (int col = 0; col < m_mapWidth; ++col) {
            m_map[row][col] = TILE_AIR;
        }
    }

    for (int col = 0; col < m_mapWidth; ++col) {
        m_map[17][col] = TILE_GROUND;
        m_map[18][col] = TILE_GROUND;
    }

    m_map[17][15] = TILE_AIR; m_map[18][15] = TILE_AIR;
    m_map[17][16] = TILE_AIR; m_map[18][16] = TILE_AIR;
    m_map[17][17] = TILE_AIR; m_map[18][17] = TILE_AIR;

    m_map[17][35] = TILE_AIR; m_map[18][35] = TILE_AIR;
    m_map[17][36] = TILE_AIR; m_map[18][36] = TILE_AIR;
    m_map[17][37] = TILE_AIR; m_map[18][37] = TILE_AIR;

    for (int col = 55; col <= 58; ++col) {
        m_map[17][col] = TILE_AIR;
        m_map[18][col] = TILE_AIR;
    }

    m_map[17][75] = TILE_AIR; m_map[18][75] = TILE_AIR;
    m_map[17][76] = TILE_AIR; m_map[18][76] = TILE_AIR;
    m_map[17][77] = TILE_AIR; m_map[18][77] = TILE_AIR;

    m_map[13][10] = TILE_QUESTION; m_map[13][11] = TILE_QUESTION; m_map[13][12] = TILE_QUESTION;
    m_map[10][25] = TILE_QUESTION; m_map[10][26] = TILE_QUESTION;
    m_map[13][40] = TILE_QUESTION; m_map[13][41] = TILE_QUESTION;
    m_map[13][42] = TILE_QUESTION; m_map[13][43] = TILE_QUESTION;
    m_map[10][60] = TILE_QUESTION; m_map[10][61] = TILE_QUESTION;
    m_map[13][80] = TILE_QUESTION; m_map[13][81] = TILE_QUESTION; m_map[13][82] = TILE_QUESTION;

    m_map[15][8] = TILE_HARD; m_map[15][9] = TILE_HARD; m_map[15][10] = TILE_HARD;
    m_map[12][20] = TILE_HARD; m_map[12][21] = TILE_HARD; m_map[12][22] = TILE_HARD; m_map[12][23] = TILE_HARD;
    m_map[15][30] = TILE_HARD; m_map[15][31] = TILE_HARD;
    m_map[12][45] = TILE_HARD; m_map[12][46] = TILE_HARD; m_map[12][47] = TILE_HARD;
    m_map[15][50] = TILE_HARD; m_map[15][51] = TILE_HARD; m_map[15][52] = TILE_HARD;
    m_map[12][65] = TILE_HARD; m_map[12][66] = TILE_HARD; m_map[12][67] = TILE_HARD; m_map[12][68] = TILE_HARD;
    m_map[15][70] = TILE_HARD; m_map[15][71] = TILE_HARD;
    m_map[12][85] = TILE_HARD; m_map[12][86] = TILE_HARD; m_map[12][87] = TILE_HARD;

    m_map[14][28] = PIPE_TOP_LEFT; m_map[14][29] = PIPE_TOP_RIGHT;
    m_map[15][28] = PIPE_BOTTOM_LEFT; m_map[15][29] = PIPE_BOTTOM_RIGHT;
    m_map[16][28] = PIPE_BOTTOM_LEFT; m_map[16][29] = PIPE_BOTTOM_RIGHT;

    m_map[15][52] = PIPE_TOP_LEFT; m_map[15][53] = PIPE_TOP_RIGHT;
    m_map[16][52] = PIPE_BOTTOM_LEFT; m_map[16][53] = PIPE_BOTTOM_RIGHT;

    m_map[14][90] = PIPE_TOP_LEFT; m_map[14][91] = PIPE_TOP_RIGHT;
    m_map[15][90] = PIPE_BOTTOM_LEFT; m_map[15][91] = PIPE_BOTTOM_RIGHT;
    m_map[16][90] = PIPE_BOTTOM_LEFT; m_map[16][91] = PIPE_BOTTOM_RIGHT;

    m_map[16][12] = ENEMY_SPAWN;
    m_map[16][22] = ENEMY_SPAWN;
    m_map[16][42] = ENEMY_SPAWN;
    m_map[16][62] = ENEMY_SPAWN;
    m_map[16][82] = ENEMY_SPAWN;

    m_map[16][5] = COIN_SPAWN; m_map[16][6] = COIN_SPAWN; m_map[16][7] = COIN_SPAWN;
    m_map[16][30] = COIN_SPAWN; m_map[16][31] = COIN_SPAWN; m_map[16][32] = COIN_SPAWN;
    m_map[16][50] = COIN_SPAWN; m_map[16][51] = COIN_SPAWN;
    m_map[16][70] = COIN_SPAWN; m_map[16][71] = COIN_SPAWN; m_map[16][72] = COIN_SPAWN;
    m_map[16][90] = COIN_SPAWN; m_map[16][92] = COIN_SPAWN;

    m_map[16][96] = FLAG_POLE;
}