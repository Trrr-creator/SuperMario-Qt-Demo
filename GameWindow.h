#pragma once

#include <QWidget>

class GameEngine;

class GameWindow : public QWidget
{
    Q_OBJECT

public:
    explicit GameWindow(QWidget *parent = nullptr);

    void setEngine(GameEngine *engine);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    void drawParallaxBackground(QPainter *painter, int cameraX);
    void drawHUD(QPainter *painter);
    void drawPauseOverlay(QPainter *painter);

    GameEngine *m_engine;
    static constexpr int WINDOW_WIDTH = 800;
    static constexpr int WINDOW_HEIGHT = 600;
    static constexpr const char *BG_COLOR = "#5C94FC";
};