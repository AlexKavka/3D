#include "window.h"
#include "ui_window.h"

window::window(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::window)
{
    ui->setupUi(this);
    in = new inp(this);
    g = new Graphics(this);

    setWindowTitle("Поверхность");
    setMaximumSize(16777215, 16777215);

    connect(in, SIGNAL(updD()), this, SLOT(updateData()));
    connect(in, SIGNAL(updV()), this, SLOT(updateView()));

    connect(this, SIGNAL(Resize(QWidget*)), g->R1, SLOT(Sized(QWidget*)));
    connect(g->R1, SIGNAL(finished()), this, SLOT(next()));
    connect(this, SIGNAL(Resize(QWidget*)), g->R2, SLOT(Sized(QWidget*)));
    connect(g->R2, SIGNAL(finished()), this, SLOT(next()));
    connect(this, SIGNAL(Resize(QWidget*)), g->R3, SLOT(Sized(QWidget*)));
    connect(g->R3, SIGNAL(finished()), this, SLOT(next()));
    connect(this, SIGNAL(Resize(QWidget*)), g->R4, SLOT(Sized(QWidget*)));
    connect(g->R4, SIGNAL(finished()), this, SLOT(next()));

    ui->scrollArea->setWidget(in);
    ui->scrollArea->setWidgetResizable(true);

    updateData();

    g->R1->start();
    g->R2->start();
    g->R3->start();
    g->R4->start();
}

window::~window()
{
    delete ui;
    delete g;
    delete in;
}

void window::next()
{
    if(in->wat->ready = g->R1->ready && g->R2->ready && g->R3->ready && g->R4->ready) g->update();
}

void window::updateData()
{
    g->R1->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);
    g->R2->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);
    g->R3->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);
    g->R4->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);

    g->R1->n = in->co + 3;
    g->R2->n = in->co + 3;
    g->R3->n = in->co + 3;
    g->R4->n = in->co + 3;

    for (int i = 0; i < g->R1->n - 3; ++i) {
        Point a(in->f[i]->a1->text().toDouble(), in->f[i]->b1->text().toDouble(), in->f[i]->c1->text().toDouble());
        Point b(in->f[i]->a2->text().toDouble(), in->f[i]->b2->text().toDouble(), in->f[i]->c2->text().toDouble());
        Point c(in->f[i]->a3->text().toDouble(), in->f[i]->b3->text().toDouble(), in->f[i]->c3->text().toDouble());
        g->R1->data[i + 3] = Poligon(a, b, c, QColor(in->f[i]->r->text().toDouble(), in->f[i]->g->text().toDouble(), in->f[i]->b->text().toDouble()));
    }

    for (int i = 0; i < g->R2->n - 3; ++i) {
        Point a(in->f[i]->a1->text().toDouble(), in->f[i]->b1->text().toDouble(), in->f[i]->c1->text().toDouble());
        Point b(in->f[i]->a2->text().toDouble(), in->f[i]->b2->text().toDouble(), in->f[i]->c2->text().toDouble());
        Point c(in->f[i]->a3->text().toDouble(), in->f[i]->b3->text().toDouble(), in->f[i]->c3->text().toDouble());
        g->R2->data[i + 3] = Poligon(a, b, c, QColor(in->f[i]->r->text().toDouble(), in->f[i]->g->text().toDouble(), in->f[i]->b->text().toDouble()));
    }

    for (int i = 0; i < g->R3->n - 3; ++i) {
        Point a(in->f[i]->a1->text().toDouble(), in->f[i]->b1->text().toDouble(), in->f[i]->c1->text().toDouble());
        Point b(in->f[i]->a2->text().toDouble(), in->f[i]->b2->text().toDouble(), in->f[i]->c2->text().toDouble());
        Point c(in->f[i]->a3->text().toDouble(), in->f[i]->b3->text().toDouble(), in->f[i]->c3->text().toDouble());
        g->R3->data[i + 3] = Poligon(a, b, c, QColor(in->f[i]->r->text().toDouble(), in->f[i]->g->text().toDouble(), in->f[i]->b->text().toDouble()));
    }

    for (int i = 0; i < g->R4->n - 3; ++i) {
        Point a(in->f[i]->a1->text().toDouble(), in->f[i]->b1->text().toDouble(), in->f[i]->c1->text().toDouble());
        Point b(in->f[i]->a2->text().toDouble(), in->f[i]->b2->text().toDouble(), in->f[i]->c2->text().toDouble());
        Point c(in->f[i]->a3->text().toDouble(), in->f[i]->b3->text().toDouble(), in->f[i]->c3->text().toDouble());
        g->R4->data[i + 3] = Poligon(a, b, c, QColor(in->f[i]->r->text().toDouble(), in->f[i]->g->text().toDouble(), in->f[i]->b->text().toDouble()));
    }

    g->R1->start();
    g->R2->start();
    g->R3->start();
    g->R4->start();
}

void window::updateView()
{
    g->R1->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);
    g->R2->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);
    g->R3->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);
    g->R4->pov = Point(in->wat->view.x, in->wat->view.y, in->wat->view.z);

    g->R1->start();
    g->R2->start();
    g->R3->start();
    g->R4->start();
}

void window::resizeEvent(QResizeEvent*) {
    emit Resize(this);
}
