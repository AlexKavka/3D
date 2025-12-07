#ifndef WATCHING_H
#define WATCHING_H

#include <QThread>
#include "surface.h"

class watching : public QThread
{
    Q_OBJECT
public:
    watching();
    Point view;
    int vec;
    bool ready;
    double delay;
    double speed;
private:
    void run() override;
    void Rotate();

signals:
    void New();
};

#endif // WATCHING_H
