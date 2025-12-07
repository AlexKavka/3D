#ifndef RENDER_H
#define RENDER_H

#include <QThread>
#include <QVector>
#include <QPainter>
#include <QWidget>
#include "surface.h"


class Render : public QThread
{
    Q_OBJECT
public:
    Render(QWidget*, int);
    ~Render();
    Poligon data[100];
    Poligon pics[100];
    Point pov;
    int n;
    QPixmap* out;
    int loseW, loseH, gretW, gretH;
    int globH, globW, globC;
    bool ready;

private:
    void run() override;

    void Varnok(QPainter*, QVector<Poligon*>, Point, Point);
    void DrawCoords(QPainter*);
    void DrawPoligon(QPainter*, Poligon, Point, Point);

    void Rotate(Point*);
    void windowPlace(Point*);

    int number;

private slots:
    void Sized(QWidget*);
};

#endif // RENDER_H
