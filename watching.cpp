#include "watching.h"

const double fps = 60;
const double pi = 3.141592653589793238462643383279;

watching::watching()
{
    delay = 1000 / fps;
    speed = pi / fps / 2;
    vec = 0;
    ready = true;
    view = Point(10, 10, 5);
}

void watching::run()
{
    while (vec) {
        Rotate();
        if (ready) {
            ready = false;
            emit New();
        }
        msleep(delay);
    }
}

void watching::Rotate()
{
    if (vec < 3) {

        Point v;
        double sp;

        if (view.y > 0) v = Point(-100*view.y / view.x, 100, 0);
        else v = Point(100*view.y / view.x, -100, 0);

        if (view.x > 0) sp = speed;
        else sp = -speed;

        if (vec == 1) {

            if (view.z + 0.005 < sqrt(view.x * view.x + view.y * view.y + view.z * view.z)) {
            double a = atan(v.x / v.y);

            Point p(view.x * cos(a) - view.y * sin(a),
                    view.x * sin(a) + view.y * cos(a),
                    view.z);

            double x = p.x * cos(-sp) + p.z * sin(-sp);
            double y = p.y;
            double z = p.z * cos(-sp) - p.x * sin(-sp);

            view.x = x * cos(-a) - y * sin(-a);
            view.y = x * sin(-a) + y * cos(-a);
            view.z = z;
        }
        }
        else {

            if (view.z - 0.005 > -sqrt(view.x * view.x + view.y * view.y + view.z * view.z)) {
            double a = atan(v.x / v.y);

            Point p(view.x * cos(a) - view.y * sin(a),
                    view.x * sin(a) + view.y * cos(a),
                    view.z);

            double x = p.x * cos(sp) + p.z * sin(sp);
            double y = p.y;
            double z = p.z * cos(sp) - p.x * sin(sp);

            view.x = x * cos(-a) - y * sin(-a);
            view.y = x * sin(-a) + y * cos(-a);
            view.z = z;
        }
        }
    }
    else {
        if (vec == 3) {

            double x = view.x * cos(-speed) - view.y * sin(-speed);
            double y = view.x * sin(-speed) + view.y * cos(-speed);

            view.x = x;
            view.y = y;

        }
        else {

            double x = view.x * cos(speed) - view.y * sin(speed);
            double y = view.x * sin(speed) + view.y * cos(speed);

            view.x = x;
            view.y = y;

        }
    }
}
