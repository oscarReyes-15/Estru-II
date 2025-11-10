#include <QApplication>
#include "gamestate.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qDebug() << "start game";
    GameState Gs;

    return a.exec();
}
