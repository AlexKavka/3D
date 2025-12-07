#include "surface.h"
#include <QDebug>

Seg::Seg()
{
    start = Point(0, 0);
    end = Point(0, 0);
    parts.resize(100);
    longs.resize(100);
    c = 0;
}

Seg::Seg(Point a, Point b) {
    start = a;
    end = b;
    parts.resize(100);
    longs.resize(100);
    c = 0;
}

double dot[2];
bool cross(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4) {
    double n;
    if (y2 - y1 != 0) {
        double q = (x2 - x1) / (y1 - y2);
        double sn = (x3 - x4) + (y3 - y4) * q; if (!sn) { return false; }
        double fn = (x3 - x1) + (y3 - y1) * q;
        n = fn / sn;

    }
    else {
        if (!(y3 - y4)) { return false; }
        n = (y3 - y1) / (y3 - y4);

    }
    dot[0] = (x4 - x3) * n;
    dot[1] = (y4 - y3) * n;

    if (n < 0 || sqrt(dot[0] * dot[0] + dot[1] * dot[1]) > sqrt((x3 - x4) * (x3 - x4) + (y3 - y4) * (y3 - y4))) {return false;}
    dot[0] += x3;
    dot[1] += y3;
    if (sqrt((x1 - dot[0]) * (x1 - dot[0]) + (y1 - dot[1]) * (y1 - dot[1])) > sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2))) {return false;}
    if (sqrt((x2 - dot[0]) * (x2 - dot[0]) + (y2 - dot[1]) * (y2 - dot[1])) > sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2))) {return false;}

    return true;
}

void Seg::addPart(Seg s) {

    if (cross(start.x, start.y, end.x, end.y, s.start.x, s.start.y, s.end.x, s.end.y)) {
        longs[c] = sqrt((start.x - dot[0])*(start.x - dot[0]) + (start.y - dot[1])*(start.y - dot[1]));

        if (longs[c] > 0) {
            int i = c - 1;
            while (i > -1 && longs[c] != longs[i]) i--;

            if (i == -1) {
                parts[c] = Point(dot[0], dot[1]);
                c++;
            }
        }
    }

    int i = c;
    while (i > 1 && longs[i - 1] < longs[i - 2]) {

        double t = longs[i - 1];
        longs[i - 1] = longs[i - 2];
        longs[i - 2] = t;

        Point p = parts[i - 1];
        parts[i - 1] = parts[i - 2];
        parts[i - 2] = p;

        i--;
    }
}

void Seg::operator= (Seg s) {
    start = s.start;
    end = s.end;
    parts.resize(100);
    longs.resize(100);
}

Color::Color()
{
}

Color::Color(int a, int bi, int c)
{
    r = a;
    g = bi;
    b = c;
}

Color Color::perc(double i)
{
    return Color(int(r * i), int(g * i), int(b * i));
}

Color Color::operator+ (Color k)
{
    return Color(r + k.r, g + k.g, b + k.b);
}

void Color::operator= (Color k)
{
    r = k.r;
    g = k.g;
    b = k.b;
}

Surface::Surface()
{
}

Surface::Surface(double x, double y, double z)
{
    a = x;
    b = y;
    c = z;
}

void Surface::operator= (Surface it)
{
    a = it.a;
    b = it.b;
    c = it.c;
}

void Point::operator= (Point it)
{
    x = it.x;
    y = it.y;
    z = it.z;
}

Point::Point()
{
}

bool Point::operator==(Point a) {
    return (x == a.x && y == a.y);
}

Point::Point(double a, double b)
{
    x = a;
    y = b;
    z = 0;
}

Point::Point(double a, double b, double c)
{
    x = a;
    y = b;
    z = c;
}

Poligon::Poligon() {
    a = Point(0, 0, 0);
    b = Point(0, 0, 0);
    c = Point(0, 0, 0);
    cock = QColor(0, 0, 0);
}

void Poligon::operator= (Poligon it) {
    a = it.a;
    b = it.b;
    c = it.c;
    cock = it.cock;
}

Poligon::Poligon(Point x, Point y, Point z, QColor col) {
    a = x;
    b = y;
    c = z;
    cock = col;
}

crosser Poligon::Cross(Point p1, Point p2, Point p3, Point p4) {
        crosser fix; fix.dot = Point(0, 0); fix.is = false;
        double n;

        if (p2.y - p1.y != 0) {
            double q = (p2.x - p1.x) / (p1.y - p2.y);
            double sn = (p3.x - p4.x) + (p3.y - p4.y) * q; if (!sn) { return fix; }
            double fn = (p3.x - p1.x) + (p3.y - p1.y) * q;
            n = fn / sn;
        }
        else {
            if (!(p3.y - p4.y)) { return fix; }
            n = (p3.y - p1.y) / (p3.y - p4.y);
        }

        fix.dot.x = (p4.x - p3.x) * n;
        fix.dot.y = (p4.y - p3.y) * n;

        if (n < 0 || sqrt(fix.dot.x * fix.dot.x + fix.dot.y * fix.dot.y) > sqrt((p3.x - p4.x) * (p3.x - p4.x) + (p3.y - p4.y) * (p3.y - p4.y))) {return fix;}

        fix.dot.x += p3.x;
        fix.dot.y += p3.y;

        if (sqrt((p1.x - fix.dot.x) * (p1.x - fix.dot.x) + (p1.y - fix.dot.y) * (p1.y - fix.dot.y)) > sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y))) {return fix;}
        if (sqrt((p2.x - fix.dot.x) * (p2.x - fix.dot.x) + (p2.y - fix.dot.y) * (p2.y - fix.dot.y)) > sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y))) {return fix;}

        fix.is = true;
        return fix;
}

bool Poligon::isIn(Point w1, Point w2, Poligon p) {

    if (p.a.x < w1.x) return false;
    if (p.a.x > w2.x) return false;
    if (p.a.y < w1.y) return false;
    if (p.a.y > w2.y) return false;

    if (p.b.x < w1.x) return false;
    if (p.b.x > w2.x) return false;
    if (p.b.y < w1.y) return false;
    if (p.b.y > w2.y) return false;

    if (p.c.x < w1.x) return false;
    if (p.c.x > w2.x) return false;
    if (p.c.y < w1.y) return false;
    if (p.c.y > w2.y) return false;

    return true; 
}

bool Poligon::isIn(Point aa) {
    int n = 0;
    crosser t[3];

    t[n] = Cross(Point(0, 0), aa, a, b);
    if (t[n].is) n++;

    t[n] = Cross(Point(0, 0), aa, b, c);
    if (t[n].is) n++;

    t[n] = Cross(Point(0, 0), aa, c, a);
    if (t[n].is) n++;

    return (n % 2 == 1);
}

bool Poligon::isOut(Point v1, Point v2, Poligon p) {
    Point w1 = v1, w2(v1.x, v2.y), w3 = v2, w4(v2.x, v1.y);
    return (p.isIn(w1) && p.isIn(w2) && p.isIn(w3) && p.isIn(w4));
}

bool Poligon::isIn(Point w1, Point w2, Point aa) {

    if (aa.x <= w1.x) return false;
    if (aa.x >= w2.x) return false;
    if (aa.y <= w1.y) return false;
    if (aa.y >= w2.y) return false;

    return true;
}
