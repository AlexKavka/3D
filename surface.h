#ifndef SURFACE_H
#define SURFACE_H
#include <cmath>

#include <QVector>
#include <QColor>

class Surface
{
public:
    Surface();
    Surface(double, double, double);

    double a, b, c;
    void operator= (Surface);
};

class Color
{
public:
    int r, g, b;
    Color();
    Color(int, int, int);
    Color perc(double);

    Color operator+ (Color);
    void operator= (Color);
};

class Point
{
public:
    Point();
    Point(double, double);
    Point(double, double, double);
    double x, y, z;

    void operator= (Point);
    bool operator== (Point);
};

class Seg
{
public:
    Seg();
    Seg(Point, Point);
    QVector<Point> parts;
    QVector<double> longs;

    int c;
    void addPart(Seg);

    Point start, end;

    void operator= (Seg);
};

struct crosser {
    Point dot;
    bool is;
};

class Poligon
{
public:
    Poligon();
    Poligon(Point, Point, Point, QColor);
    Point a, b, c;
    QColor cock;

    crosser Cross(Point, Point, Point, Point);

    bool isIn(Point, Point, Poligon);
    bool isOut(Point, Point, Poligon);

    bool isIn(Point, Point, Point);
    bool isIn(Point);

    void operator= (Poligon);
};

#endif // SURFACE_H
