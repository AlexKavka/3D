#ifndef GRAPHIC_H
#define GRAPHIC_H

#include <QWidget>

#include "render.h"

class Graphics : public QWidget
{
    Q_OBJECT
public:
    Graphics(QWidget* parent);
    ~Graphics();
    Render* R1, *R2, *R3, *R4;
    int W, H;

protected:
    void paintEvent(QPaintEvent*);
};

#endif // GRAPHIC_H
