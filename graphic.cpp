#include "graphic.h"

Graphics::Graphics(QWidget* parent) : QWidget(parent)
{
    setGeometry(360, 10, 1440, 1080);
    R1 = new Render(parent, 1);
    R2 = new Render(parent, 2);
    R3 = new Render(parent, 3);
    R4 = new Render(parent, 4);
    W = 1440;
    H = 1080;
}

Graphics::~Graphics()
{
    delete R1;
    delete R2;
    delete R3;
    delete R4;
}

void Graphics::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);

    p.drawPixmap(R1->loseW, R1->loseH, *(R1->out));
    p.drawPixmap(R2->loseW, R2->loseH, *(R2->out));
    p.drawPixmap(R3->loseW, R3->loseH, *(R3->out));
    p.drawPixmap(R4->loseW, R4->loseH, *(R4->out));
    p.setPen(QColor("#aaa"));
    p.drawText(QRectF(5, 5, 80, 15), QString::number(R1->globW) + 'x' + QString::number(R1->globH));

    p.end();
}
