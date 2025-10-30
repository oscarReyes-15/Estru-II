#include <QApplication>
#include "gamestatemanager.h"
#include "nivel.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    GameStateManager *GSM = new GameStateManager ();

    return a.exec();
}
