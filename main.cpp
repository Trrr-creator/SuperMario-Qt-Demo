#include <QApplication>
#include "GameWindow.h"
#include "GameEngine.h"
#include "SoundManager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    SoundManager::instance().init();

    GameWindow window;
    GameEngine engine(&window);
    window.setEngine(&engine);

    window.show();

    int result = app.exec();

    SoundManager::instance().cleanup();

    return result;
}