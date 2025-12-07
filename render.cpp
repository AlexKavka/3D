#include "render.h"
#include <cmath>
#include <QDebug>

const double pi = 3.141592653589793238462643383279;
const double dif = 0.01;
const double spaceSize = 10;

Render::Render(QWidget* parent, int no)
{
    ready = true;
    pov = Point(10, 10, 5);
    number = no;
    n = 3;
    data[0] = Poligon(Point(-spaceSize + dif, -spaceSize - dif, -spaceSize), Point(-spaceSize - dif, -spaceSize + dif, -spaceSize), Point(-spaceSize, -spaceSize, spaceSize), QColor("#00aaff"));
    data[1] = Poligon(Point(-spaceSize + dif, -spaceSize, -spaceSize - dif), Point(-spaceSize - dif, -spaceSize, -spaceSize + dif), Point(-spaceSize, spaceSize, -spaceSize), QColor("#00ff00"));
    data[2] = Poligon(Point(-spaceSize, -spaceSize + dif, -spaceSize - dif), Point(-spaceSize, -spaceSize - dif, -spaceSize + dif), Point(spaceSize, -spaceSize, -spaceSize), QColor("#ffaa00"));

    out = new QPixmap;
    Sized(parent);
}

Render::~Render()
{
    delete out;
}

void Render::Sized(QWidget* at)
{
    if (ready) {
        delete out;
        globH = at->height() - 10;
        globW = at->width() - 360;
        globC = (globH < globW) ? globH : globW;
        switch (number) {
            case 1:
                loseH = 0;
                loseW = 0;
                gretH = globH / 2;
                gretW = globW / 2;
                break;
            case 2:
                loseH = 0;
                loseW = globW / 2;
                gretH = globH / 2;
                gretW = globW;
                break;
            case 3:
                loseH = globH / 2;
                loseW = 0;
                gretH = globH;
                gretW = globW / 2;
                break;
            default:
                loseH = globH / 2;
                loseW = globW / 2;
                gretH = globH;
                gretW = globW;
                break;
        }
        out = new QPixmap(globW / 2, globH / 2);
        start();
    }
}

double Z(Poligon pop, double x, double y) {
    double A = (pop.b.y - pop.a.y) * (pop.c.z - pop.a.z) - (pop.c.y - pop.a.y) * (pop.b.z - pop.a.z);
    double B = (pop.b.z - pop.a.z) * (pop.c.x - pop.a.x) - (pop.b.x - pop.a.x) * (pop.c.z - pop.a.z);
    double C = (pop.b.x - pop.a.x) * (pop.c.y - pop.a.y) - (pop.b.y - pop.a.y) * (pop.c.x - pop.a.x);
    double D = -A * pop.a.x - B * pop.a.y - C * pop.a.z;

    if (C != 0) return -(A * x + B * y + D) / C;
    else return C;
}

bool Near(Poligon* p1, Poligon* p2, Point rad) {
    return (Z(*p1, rad.x, rad.y) >= Z(*p2, rad.x, rad.y));
}

int PoligonPlace (Poligon* pol, Point window1, Point window2) {

    bool f = false;

    if (pol->Cross(pol->a, pol->b, Point(window1.x, window1.y), Point(window2.x, window1.y)).is) f = true;

    if (pol->Cross(pol->a, pol->b, Point(window2.x, window1.y), Point(window2.x, window2.y)).is) f = true;

    if (pol->Cross(pol->a, pol->b, Point(window2.x, window2.y), Point(window1.x, window2.y)).is) f = true;

    if (pol->Cross(pol->a, pol->b, Point(window1.x, window1.y), Point(window1.x, window2.y)).is) f = true;


    if (pol->Cross(pol->b, pol->c, Point(window1.x, window1.y), Point(window2.x, window1.y)).is) f = true;

    if (pol->Cross(pol->b, pol->c, Point(window2.x, window1.y), Point(window2.x, window2.y)).is) f = true;

    if (pol->Cross(pol->b, pol->c, Point(window2.x, window2.y), Point(window1.x, window2.y)).is) f = true;

    if (pol->Cross(pol->b, pol->c, Point(window1.x, window1.y), Point(window1.x, window2.y)).is) f = true;


    if (pol->Cross(pol->a, pol->c, Point(window1.x, window1.y), Point(window2.x, window1.y)).is) f = true;


    if (pol->Cross(pol->a, pol->c, Point(window2.x, window1.y), Point(window2.x, window2.y)).is) f = true;

    if (pol->Cross(pol->a, pol->c, Point(window2.x, window2.y), Point(window1.x, window2.y)).is) f = true;

    if (pol->Cross(pol->a, pol->c, Point(window1.x, window1.y), Point(window1.x, window2.y)).is) f = true;

    if (f) return 0;

    if (pol->isIn(window1, window2, *pol)) return 0;

    if (pol->isOut(window1, window2, *pol)) return 1;

    return -1;
}

double len (Point a, Point b) {
    return sqrt((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y));
}

void Render::DrawPoligon(QPainter* p, Poligon pol, Point window1, Point window2) {

        Point w1 = window1, w2(window1.x, window2.y), w3 = window2, w4(window2.x, window1.y);
        int n = 0;
        QPointF outro[12];
        crosser t;

        if (pol.isIn(window1, window2, pol.b)) {
            outro[n] = QPointF(pol.b.x - loseW, pol.b.y - loseH);
            n++;
        }
        if (pol.isIn(window1, window2, pol.c)) {
            outro[n] = QPointF(pol.c.x - loseW, pol.c.y - loseH);
            n++;
        }
        if (pol.isIn(window1, window2, pol.a)) {
            outro[n] = QPointF(pol.a.x - loseW, pol.a.y - loseH);
            n++;
        }


        if (pol.isIn(w2)) {
            outro[n] = QPointF(w2.x - loseW, w2.y - loseH);
            n++;
        }
        if (pol.isIn(w3)) {
            outro[n] = QPointF(w3.x - loseW, w3.y - loseH);
            n++;
        }
        if (pol.isIn(w4)) {
            outro[n] = QPointF(w4.x - loseW, w4.y - loseH);
            n++;
        }
        if (pol.isIn(w1)) {
            outro[n] = QPointF(w1.x - loseW, w1.y - loseH);
            n++;
        }


        t = pol.Cross(pol.a, pol.b, w1, w2);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.b, pol.c, w1, w2);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.c, pol.a, w1, w2);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        //------------

        t = pol.Cross(pol.a, pol.b, w2, w3);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.b, pol.c, w2, w3);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.c, pol.a, w2, w3);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        //-----------

        t = pol.Cross(pol.a, pol.b, w3, w4);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.b, pol.c, w3, w4);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.c, pol.a, w3, w4);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        //-------

        t = pol.Cross(pol.a, pol.c, w4, w1);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.c, pol.b, w4, w1);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        t = pol.Cross(pol.b, pol.a, w4, w1);
        if (t.is) {
            outro[n] = QPointF(t.dot.x - loseW, t.dot.y - loseH);
            n++;
        }

        //------

        p->setPen(QPen(pol.cock, 0));
        p->setBrush(QBrush(pol.cock));

        QPointF kek[3];
        kek[0] = outro[0];

        for (int i = 1; i < n - 1; ++i) {
            for (int j = i; j < n; ++j) {
                kek[1] = outro[i];
                kek[2] = outro[j];
                p->drawPolygon(kek, 3);
            }
        }
/*
        p->setPen("#777");
        p->drawLine(QPointF(w1.x, w1.y), QPointF(w2.x, w2.y));
        p->drawLine(QPointF(w3.x, w3.y), QPointF(w2.x, w2.y));
        p->drawLine(QPointF(w3.x, w3.y), QPointF(w4.x, w4.y));
        p->drawLine(QPointF(w1.x, w1.y), QPointF(w4.x, w4.y));
*/
}

Point lepra (Point p1, Point p2)
{
    Point p(p2.x - p1.x, p2.y - p1.y, p2.z - p1.z);

    p.x = p1.x + p.x / 2;
    p.y = p1.y + p.y / 2;
    p.z = p1.z + p.z / 2;

    return p;
}
Point Visible(Poligon pol, Point window1, Point window2) {
    Point w1 = window1, w2(window1.x, window2.y), w3 = window2, w4(window2.x, window1.y);
    crosser t;

    if (pol.isIn(window1, window2, pol.b)) return pol.b;

    if (pol.isIn(window1, window2, pol.c)) return pol.c;

    if (pol.isIn(window1, window2, pol.a)) return pol.a;


    if (pol.isIn(w2)) return w2;

    if (pol.isIn(w3)) return w3;

    if (pol.isIn(w4)) return w4;

    if (pol.isIn(w1)) return w1;


    t = pol.Cross(pol.a, pol.b, w1, w2);
    if (t.is) return t.dot;

    t = pol.Cross(pol.b, pol.c, w1, w2);
    if (t.is) return t.dot;

    t = pol.Cross(pol.c, pol.a, w1, w2);
    if (t.is) return t.dot;

    //------------

    t = pol.Cross(pol.a, pol.b, w2, w3);
    if (t.is) return t.dot;

    t = pol.Cross(pol.b, pol.c, w2, w3);
    if (t.is) return t.dot;

    t = pol.Cross(pol.c, pol.a, w2, w3);
    if (t.is) return t.dot;

    //-----------

    t = pol.Cross(pol.a, pol.b, w3, w4);
    if (t.is) return t.dot;

    t = pol.Cross(pol.b, pol.c, w3, w4);
    if (t.is) return t.dot;

    t = pol.Cross(pol.c, pol.a, w3, w4);
    if (t.is) return t.dot;

    //-------

    t = pol.Cross(pol.a, pol.c, w4, w1);
    if (t.is) return t.dot;

    t = pol.Cross(pol.c, pol.b, w4, w1);
    if (t.is) return t.dot;

    t = pol.Cross(pol.b, pol.a, w4, w1);
    if (t.is) return t.dot;

    return w1;
}

void Render::Varnok(QPainter* paint, QVector<Poligon*> pols, Point window1, Point window2) {

    QVector<Poligon*> fone, iner;

    for (int i = 0; i < pols.size(); ++i) {
        int type = PoligonPlace(pols[i], window1, window2);
            if (type == 1) {
                fone.append(pols[i]);
            }
            else if (type == 0) {
                iner.append(pols[i]);
            }
    }

    if (iner.size() == 0 && fone.size() == 0) {
        return;
    }
    if (iner.size() == 1 && fone.size() == 0) {
        DrawPoligon(paint, *iner[0], window1, window2);
        return;
    }
    if (iner.size() == 0 && fone.size() > 0) {
        int max = 0;
        for (int i = 1; i < fone.size(); ++i) {
            if (Near(fone[i], fone[max], Visible(*fone[i], window1, window2))) {
                max = i;
            }
        }

        QPointF out[4] = {QPointF(window1.x - loseW, window1.y - loseH), QPointF(window1.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window1.y - loseH)};
        paint->setPen(QPen(fone[max]->cock, 0));
        paint->setBrush(QBrush(fone[max]->cock));
        paint->drawPolygon(out, 4);
        return;
    }

    if (iner.size() == 1 && fone.size() > 0) {
        int max = 0;
        for (int i = 1; i < fone.size(); ++i) {
            if (Near(fone[i], fone[max], Visible(*fone[i], window1, window2))) {
                max = i;
            }
        }

        if (Near(iner[0], fone[max], Visible(*fone[0], window1, window2))) {
            QPointF out[4] = {QPointF(window1.x - loseW, window1.y - loseH), QPointF(window1.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window1.y - loseH)};
            paint->setPen(QPen(fone[max]->cock, 1));
            paint->setBrush(QBrush(fone[max]->cock));
            paint->drawPolygon(out, 4);

            DrawPoligon(paint, *iner[0], window1, window2);
            return;
        }
    }

    if (iner.size() > 0 && fone.size() > 0) {
        int max = 0;
        for (int i = 1; i < fone.size(); ++i) {
            if (Near(fone[i], fone[max], Visible(*fone[i], window1, window2))) {
                max = i;
            }
        }

        bool v = true;
        for (int i = 0; i < iner.size(); ++i) {
            if (Near(iner[i], fone[max], Visible(*iner[i], window1, window2))) {
                v = false;
            }
        }

        if (v) {
            QPointF out[4] = {QPointF(window1.x - loseW, window1.y - loseH), QPointF(window1.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window1.y - loseH)};
            paint->setPen(QPen(fone[max]->cock, 0));
            paint->setBrush(QBrush(fone[max]->cock));
            paint->drawPolygon(out, 4);
            return;
        }
    }

    for (int i = 0; i < fone.size(); ++i) iner.append(fone[i]);

    if ((window2.x - window1.x < 1) || (window2.y - window1.y < 1)) {
        int max = 0;
        for (int i = 0; i < iner.size(); ++i) {
            if (Near(iner[i], iner[max], Visible(*iner[i], window1, window2))) max = i;
        }

        QPointF out[4] = {QPointF(window1.x - loseW, window1.y - loseH), QPointF(window1.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window2.y - loseH), QPointF(window2.x - loseW, window1.y - loseH)};
        paint->setPen(QPen(iner[max]->cock, 0));
        paint->setBrush(QBrush(iner[max]->cock));
        paint->drawPolygon(out, 4);

        return;
    }

    Point window7((window1.x + window2.x) / 2, (window1.y + window2.y) / 2);
    Point window3(window7.x, window1.y);
    Point window4(window7.x, window2.y);
    Point window5(window1.x, window7.y);
    Point window6(window2.x, window7.y);

    Varnok(paint, iner, window1, window7);
    Varnok(paint, iner, window7, window2);
    Varnok(paint, iner, window5, window4);
    Varnok(paint, iner, window3, window6);
}

void Render::run()
{
    ready = false;
    out->fill(Qt::black);

    QPainter p;
    p.begin(out);
    p.setRenderHint(QPainter::Antialiasing);

    QVector<Poligon*> link;

    for (int i = 0; i < n; ++i) {
        pics[i] = data[i];

        Rotate(&pics[i].a);
        windowPlace(&pics[i].a);

        Rotate(&pics[i].b);
        windowPlace(&pics[i].b);

        Rotate(&pics[i].c);
        windowPlace(&pics[i].c);

        if (PoligonPlace(&pics[i], Point(loseW, loseH), Point(gretW, gretH)) != -1)
            link.append(&pics[i]);
    }

    Varnok(&p, link, Point(loseW, loseH), Point(gretW, gretH));

    DrawCoords(&p);

    p.end();
    ready = true;
}

void Render::DrawCoords(QPainter* p)
{
    p->setPen(QPen(QColor("#00aaff")));
    p->drawText(QRectF(pics[0].c.x - loseW, pics[0].c.y - 20 - loseH, 100, 20), "z");
    p->setPen(QPen(QColor("#00aa00")));
    p->drawText(QRectF(pics[1].c.x - loseW, pics[1].c.y - 20 - loseH, 100, 20), "y");
    p->setPen(QPen(QColor("#ffaa00")));
    p->drawText(QRectF(pics[2].c.x - loseW, pics[2].c.y - 20 - loseH, 100, 20), "x");
}

void Render::Rotate(Point* pon)
{
    double a;

    if (pov.y > 0)
        a = atan(pov.x / pov.y);
    else
        a = pi + atan(pov.x / pov.y);

    Point p(pon->x * cos(a) - pon->y * sin(a),
            pon->x * sin(a) + pon->y * cos(a),
            pon->z);

    double y = pov.x * sin(a) + pov.y * cos(a);
    double z = pov.z;

    if (z > 0)
        a = atan(y / z);
    else
        a = pi + atan(y / z);

    pon->x = p.x;
    pon->y = p.y * cos(a) - p.z * sin(a);
    pon->z = p.y * sin(a) + p.z * cos(a);
}

void Render::windowPlace(Point* pon)
{
    pon->x = pon->x * globC / 32 + globW / 2;
    pon->y = pon->y * globC / 32 + globH / 2;
    pon->z = pon->z;
}
