#include "player.h"
#include <QDebug>

Player::Player(int x, int y, QString imageRoute):
    Object(x, y, imageRoute) {}


bool Player::move() {
    int x1 = x, y1 = y;

    for (int i = 0; i < keysPressed.size(); i++) {
        if ((keysPressed[i] == Qt::Key_W || keysPressed[i] == Qt::Key_Up) && !windowBoundsUp()) y -= step;
        if ((keysPressed[i] == Qt::Key_S || keysPressed[i] == Qt::Key_Down) && !windowBoundsDown()) y += step;
        if ((keysPressed[i] == Qt::Key_A || keysPressed[i] == Qt::Key_Left) && !windowBoundsLeft()) x -= step;
        if ((keysPressed[i] == Qt::Key_D || keysPressed[i] == Qt::Key_Right) && !windowBoundsRight()) x += step;
    }
    return (x1 != x || y1 != y);
}
void Player::setKeyPressed (int key) {
    if (!keysPressed.contains(key)) keysPressed.push_back(key);
}
void Player::releaseKey(int key) {
    keysPressed.removeAll(key);
}

void Player::draw(QPainter & painter) {
    painter.drawPixmap(x, y, objectSize, objectSize, image);
}

bool Player::windowBoundsUp() {
    QRect playerRect(x, y-objectSize, objectSize, objectSize);
    QRect screenRect(0, 0, windowX, windowY);
    return !screenRect.intersects(playerRect);
}
bool Player::windowBoundsDown() {
    QRect playerRect(x, y+objectSize, objectSize, objectSize);
    QRect screenRect(0, 0, windowX, windowY);
    return !screenRect.intersects(playerRect);
}
bool Player::windowBoundsLeft() {
    QRect playerRect(x - objectSize, y, objectSize, objectSize);
    QRect screenRect(0, 0, windowX, windowY);
    return !screenRect.intersects(playerRect);
}
bool Player::windowBoundsRight() {
    QRect playerRect(x + objectSize, y, objectSize, objectSize);
    QRect screenRect(0, 0, windowX, windowY);
    return !screenRect.intersects(playerRect);
}

bool Player::objectBoundsUp(Object *obj) {
    QRect playerRect(x, y-step, objectSize, objectSize);
    QRect objRect(obj->getX(), obj->getY(), obj->objectSize, obj->objectSize);
    return objRect.intersects(playerRect);
}
bool Player::objectBoundsDown(Object *obj) {
    QRect playerRect(x, y+step, objectSize, objectSize);
    QRect objRect(obj->getX(), obj->getY(), obj->objectSize, obj->objectSize);
    return objRect.intersects(playerRect);
}
bool Player::objectBoundsLeft(Object *obj) {
    QRect playerRect(x - step, y, objectSize, objectSize);
    QRect objRect(obj->getX(), obj->getY(), obj->objectSize, obj->objectSize);
    return objRect.intersects(playerRect);
}
bool Player::objectBoundsRight(Object *obj) {
    QRect playerRect(x + step, y, objectSize, objectSize);
    QRect objRect(obj->getX(), obj->getY(), obj->objectSize, obj->objectSize);
    return objRect.intersects(playerRect);
}
