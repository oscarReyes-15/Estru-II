#ifndef RULETA_H
#define RULETA_H

#include <ctime>
#include <cstdlib>
#include "Object.h"
#include "Interfaces.h"
#include <cmath>
#include <QTimer>


class Ruleta : public QObject, public Object, public RouletteProperties {
    Q_OBJECT

private:
    int Tachados[4] = {-1, -1, -1, -1};
    float angleOffset = 0.0f;
    QString labels[4] = {"Política", "Arte", "Historia", "Ciencia"};
    QTimer* timer;
    int reps = 0, peak = 0, current = -1;
    bool spinning = false;

public:
    explicit Ruleta(int x, int y, QObject* parent = nullptr)
        : QObject(parent), Object(x, y), timer(new QTimer(this)) {

        int radius = 100;
        bounds.setRect(worldX - radius, worldY - radius, radius * 2, radius * 2);

        initSeed();
        connect(timer, &QTimer::timeout, this, &Ruleta::onSpinFrame);
    }

    void initSeed() {
        static bool seeded = false;
        if (!seeded) {
            std::srand(static_cast<unsigned>(std::time(nullptr)));
            seeded = true;
        }
    }

    // --- Obtener un número aleatorio disponible ---
    int roll() {
        // Contamos cuántos están libres
        int freeCount = 0;
        for (int i = 0; i < 4; i++)
            if (Tachados[i] == -1) freeCount++;

        if (freeCount == 0) return -1; // nada más que tachar

        int resultado;
        bool valid = false;
        while (!valid) {
            resultado = std::rand() % 4 + 1;
            valid = true;
            for (int i = 0; i < 4; i++) {
                if (Tachados[i] == resultado) {
                    valid = false;
                    break;
                }
            }
        }
        return resultado;
    }

    void draw(QPainter &painter, int oX, int oY) override {
        int radius = 100;

        QRect table(oX - radius, oY - radius, radius * 2, radius * 2);
        painter.fillRect(table, Qt::black);

        QRect rect(oX - radius, oY - radius, radius * 2, radius * 2);

        QColor colors[4] = {
            QColor(230, 60, 60), QColor(60, 200, 90),
            QColor(70, 130, 240), QColor(250, 220, 50)
        };

        for (int i = 0; i < 4; ++i) {
            int startAngle = static_cast<int>((angleOffset + i * 90) * 16);
            painter.setBrush(colors[i]);
            painter.drawPie(rect, startAngle, 90 * 16);

            float midAngle = (angleOffset + i * 90 + 45) * M_PI / 180.0;
            int textX = oX + static_cast<int>(std::cos(midAngle) * radius * 0.6);
            int textY = oY - static_cast<int>(std::sin(midAngle) * radius * 0.6);

            painter.setPen(Qt::black);
            painter.setFont(QFont("Arial", 12, QFont::Bold));
            painter.drawText(QRect(textX - 40, textY - 10, 80, 20),
                             Qt::AlignCenter, labels[i]);

            if (Tachados[i] != -1) {
                painter.setPen(QPen(Qt::black, 2));
                painter.drawLine(textX - 30, textY, textX + 30, textY);
            }
        }

        painter.setPen(QPen(Qt::black, 3));
        painter.setBrush(Qt::NoBrush);
        painter.drawEllipse(rect);
    }

    void spinStep(float step = 10.0f) {
        angleOffset += step;
        if (angleOffset >= 360.0f) angleOffset -= 360.0f;
    }

    int spin() {
        if (spinning) return -1; // ya está girando, no hacer nada

        int res = roll();
        if (res == -1) return -1; // todo tachado, nada que hacer

        current = res;
        peak = 0;
        reps = 0;
        spinning = true;
        timer->start(32);
        return current;
    }

    void react(QKeyEvent *event) override {
        if (event->key() == Qt::Key_E) {
            spin();
        }
        event->accept();
    }

    void react(QMouseEvent *event) override {}

signals:
    void renderRequested();

private slots:
    void onSpinFrame() {
        spinStep(90 - (9 * reps));
        emit renderRequested();
        peak++;

        if (peak > (4 + current) * 4) { reps++; peak = 0; }
        if (reps > 10) {
            for (int i = 0; i < 4; i++) {
                if (Tachados[i] == -1) {
                    Tachados[i] = current;
                    break;
                }
            }
            timer->stop();
            spinning = false;
        }
    }
};

#endif // RULETA_H
