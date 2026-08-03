#include "GameWindow.h"
#include "GameEngine.h"
#include "Enemy.h"
#include "Coin.h"
#include "FloatingText.h"
#include "PowerUp.h"
#include "ParticleSystem.h"
#include <QPainter>
#include <QKeyEvent>

GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent)
    , m_engine(nullptr)
{
    setWindowTitle(QString::fromUtf8("超级马力欧 - Tr工作室"));
    setFixedSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    setAutoFillBackground(false);
    setFocusPolicy(Qt::StrongFocus);
}

void GameWindow::setEngine(GameEngine *engine)
{
    m_engine = engine;
}

void GameWindow::drawParallaxBackground(QPainter *painter, int cameraX)
{
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(255, 255, 255, 200));

    double cloudOffset = cameraX * 0.3;
    int cloudPositions[][2] = {{200, 80}, {600, 120}, {1100, 60}, {1600, 100}, {2200, 90}};
    for (auto &pos : cloudPositions) {
        int cx = static_cast<int>(pos[0] - cloudOffset) % (WINDOW_WIDTH + 400) - 100;
        int cy = pos[1];
        painter->drawEllipse(cx, cy, 100, 40);
        painter->drawEllipse(cx + 20, cy - 15, 60, 35);
        painter->drawEllipse(cx + 40, cy, 80, 35);
    }

    painter->setBrush(QColor(0, 160, 0));
    double hillOffset = cameraX * 0.5;
    int hillPositions[][3] = {{100, 500, 120}, {500, 480, 150}, {1000, 510, 100}, {1500, 490, 130}, {2000, 500, 110}};
    for (auto &pos : hillPositions) {
        int hx = static_cast<int>(pos[0] - hillOffset) % (WINDOW_WIDTH + 500) - 150;
        int hy = pos[1];
        int hw = pos[2];
        painter->drawEllipse(hx, hy, hw * 2, hw);
    }
}

void GameWindow::drawHUD(QPainter *painter)
{
    QFont hudFont("Microsoft YaHei", 14, QFont::Bold);
    painter->setFont(hudFont);

    // 左上：生命 x 数量
    QString livesText = QString::fromUtf8("生命 x %1").arg(m_engine->lives());
    painter->setPen(QColor(0, 0, 0));
    painter->drawText(22, 22, livesText);
    painter->setPen(Qt::white);
    painter->drawText(20, 20, livesText);

    // 中上：分数
    QString scoreText = QString::fromUtf8("分数: %1").arg(m_engine->score(), 6, 10, QChar('0'));
    QFontMetrics fm(hudFont);
    int scoreWidth = fm.horizontalAdvance(scoreText);
    int scoreX = (WINDOW_WIDTH - scoreWidth) / 2;
    painter->setPen(QColor(0, 0, 0));
    painter->drawText(scoreX + 2, 22, scoreText);
    painter->setPen(Qt::white);
    painter->drawText(scoreX, 20, scoreText);

    // 右上：时间
    QString timeText = QString::fromUtf8("时间: %1").arg(m_engine->time());
    int timeWidth = fm.horizontalAdvance(timeText);
    int timeX = WINDOW_WIDTH - timeWidth - 20;
    painter->setPen(QColor(0, 0, 0));
    painter->drawText(timeX + 2, 22, timeText);
    painter->setPen(Qt::white);
    painter->drawText(timeX, 20, timeText);
}

void GameWindow::drawPauseOverlay(QPainter *painter)
{
    painter->setBrush(QColor(0, 0, 0, 128));
    painter->setPen(Qt::NoPen);
    painter->drawRect(rect());

    painter->setPen(Qt::white);
    painter->setFont(QFont("Microsoft YaHei", 48, QFont::Bold));
    painter->drawText(rect(), Qt::AlignCenter, QString::fromUtf8("暂停"));

    painter->setFont(QFont("Microsoft YaHei", 16));
    painter->drawText(rect().adjusted(0, 80, 0, 0), Qt::AlignHCenter | Qt::AlignTop, QString::fromUtf8("按 P 或 ESC 继续游戏"));
}

void GameWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.fillRect(rect(), QColor(BG_COLOR));

    if (!m_engine) return;

    GameState state = m_engine->gameState();

    if (state == Title) {
        // 标题画面
        painter.setPen(Qt::white);
        painter.setFont(QFont("Microsoft YaHei", 48, QFont::Bold));
        painter.drawText(rect().adjusted(0, -60, 0, 0), Qt::AlignCenter, QString::fromUtf8("超级马力欧"));

        painter.setFont(QFont("Microsoft YaHei", 18));
        painter.drawText(rect().adjusted(0, 20, 0, 0), Qt::AlignHCenter | Qt::AlignTop, QString::fromUtf8("按 回车键 开始游戏"));

        // Tr工作室
        painter.setPen(QColor(200, 200, 200));
        painter.setFont(QFont("Microsoft YaHei", 12));
        painter.drawText(rect().adjusted(0, 0, -20, -20), Qt::AlignRight | Qt::AlignBottom, QString::fromUtf8("Tr工作室 出品"));

        return;
    }

    if (state == GameOver) {
        painter.setPen(QColor("#E40000"));
        painter.setFont(QFont("Microsoft YaHei", 48, QFont::Bold));
        painter.drawText(rect().adjusted(0, -60, 0, 0), Qt::AlignCenter, QString::fromUtf8("游戏结束"));

        painter.setPen(Qt::white);
        painter.setFont(QFont("Microsoft YaHei", 18));
        painter.drawText(rect().adjusted(0, 20, 0, 0), Qt::AlignHCenter | Qt::AlignTop, QString::fromUtf8("按 回车键 重新开始"));

        // Tr工作室
        painter.setPen(QColor(200, 200, 200));
        painter.setFont(QFont("Microsoft YaHei", 12));
        painter.drawText(rect().adjusted(0, 0, -20, -20), Qt::AlignRight | Qt::AlignBottom, QString::fromUtf8("Tr工作室 出品"));

        return;
    }

    // 应用屏幕震动
    painter.save();
    painter.translate(m_engine->shakeX(), m_engine->shakeY());

    int camX = m_engine->cameraX();
    drawParallaxBackground(&painter, camX);
    const_cast<TileMap &>(m_engine->tileMap()).draw(&painter, camX);
    const_cast<TileMap &>(m_engine->tileMap()).drawFlag(&painter, camX);

    for (const Coin &coin : m_engine->coins()) {
        if (!coin.isCollected()) {
            coin.draw(&painter, camX);
        }
    }

    for (PowerUp *powerUp : const_cast<QVector<PowerUp*>&>(m_engine->powerUps())) {
        if (powerUp->isActive()) {
            powerUp->draw(&painter, camX);
        }
    }

    for (Enemy *enemy : const_cast<QVector<Enemy*>&>(m_engine->enemies())) {
        if (enemy->isAlive()) {
            enemy->draw(&painter, camX);
        }
    }

    ParticleSystem::instance().draw(&painter, camX);

    for (const FloatingText &text : m_engine->floatingTexts()) {
        text.draw(&painter, camX);
    }

    const_cast<Player &>(m_engine->player()).draw(&painter, camX);

    painter.restore();

    drawHUD(&painter);

    if (state == LevelClear) {
        painter.setPen(Qt::white);
        painter.setFont(QFont("Microsoft YaHei", 36, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter, QString::fromUtf8("关卡通过！"));
    }

    if (state == Paused) {
        drawPauseOverlay(&painter);
    }
}

void GameWindow::keyPressEvent(QKeyEvent *event)
{
    if (m_engine && !event->isAutoRepeat()) {
        m_engine->handleKeyPress(event->key());
    }
    QWidget::keyPressEvent(event);
}

void GameWindow::keyReleaseEvent(QKeyEvent *event)
{
    if (m_engine && !event->isAutoRepeat()) {
        m_engine->handleKeyRelease(event->key());
    }
    QWidget::keyReleaseEvent(event);
}