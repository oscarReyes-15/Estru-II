#include "gamestatemanager.h"



GameStateManager::GameStateManager(Nivel * starter) {
    // Asignacion
    current = starter;
    GEW = new GameEngineWindow(starter);

    // Conecciones de Input
    GameEngineWindow::connect (GEW, &GameEngineWindow::keyPressed,this,
                              [this](QKeyEvent * event){ referInput(event, true); });

    GameEngineWindow::connect (GEW, &GameEngineWindow::keyReleased, this,
                              [this](QKeyEvent * event){referInput(event, false); });

    GameEngineWindow::connect (GEW, &GameEngineWindow::mousePressed,this,
    [this](QMouseEvent * event){ referInput(event);});

    Nivel::connect (current, &Nivel::render, GEW, [this](){GEW->render();});

    // Ultimo
    GEW->update();
    GEW->show();
}

GameStateManager::GameStateManager() {
    // Asignacion
    initNiveles();
    current = new Nivel(mapa[0]);
    GEW = new GameEngineWindow(current);

    // Conecciones de Input
    GameEngineWindow::connect (GEW, &GameEngineWindow::keyPressed,this,
                              [this](QKeyEvent * event){ referInput(event, true); });

    GameEngineWindow::connect (GEW, &GameEngineWindow::keyReleased, this,
                              [this](QKeyEvent * event){referInput(event, false); });

    GameEngineWindow::connect (GEW, &GameEngineWindow::mousePressed,this,
                              [this](QMouseEvent * event){ referInput(event);});

    Nivel::connect (current, &Nivel::render, GEW, [this](){GEW->render();});

    // Ultimo
    GEW->update();
    GEW->show();
}


GameStateManager::~GameStateManager () {
    delete GEW;
    delete current;
}

void GameStateManager::buscarNivel(QString key) {
    // TODO: implement level search logic here
}

void GameStateManager::referInput(QKeyEvent *event, bool pressed) {
    if (current) current->processInput(event, pressed);
    event->accept();
}

void GameStateManager::referInput(QMouseEvent *event) {
    if (current && current->processInput(event)) GEW->render ();
    event->accept();
}

void GameStateManager::initNiveles () {
    initSpawn();
    initNivel2();
}

void GameStateManager::initSpawn () {
    // Init
    QString BG = "C:/Users/oscar/Downloads/Ground.png";
    Parameters * spawn = new Parameters (BG,20,20);

    // Set images
    QString Tree = "C:/Users/oscar/Downloads/Tree1.png";
    QString Tree2 = "C:/Users/oscar/Downloads/Tree2.png";

    // Set and add objects
    QQueue <Object*> objetos;
    objetos.push_back(new Object(450, 300, Tree, "Tree"));
    objetos.push_back(new Object(100, 250, Tree2, "Tree"));

    spawn->setObjects(objetos);

    // Add map
    mapa.append(spawn);
}
void GameStateManager::initNivel2 () {}
