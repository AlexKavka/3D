#include "inp.h"
#include <QDebug>
#include <QFileDialog>

inp::inp(QWidget* parent) : QWidget(parent)
{
    setMinimumSize(350, 5480);
    setMaximumSize(350, 5480);
    setStyleSheet(".QWidget { background-color: #000; } QLabel { color: white; } QLineEdit { border-radius: 5px; border: 1px solid white; background-color: #000; color: white; } QPushButton { border-radius: 10px; border: 0px; background-color: #000; color: white; } QPushButton:hover { border-radius: 10px; border: 0px; background-color: white; color: white; } ");
    setFocusPolicy(Qt::StrongFocus);
    l1 = new QLineEdit(this);
    l2 = new QLineEdit(this);
    l3 = new QLineEdit(this);
    t1 = new QLabel(this);

    wat = new watching();

    connect(wat, SIGNAL(New()), this, SIGNAL(updV()));
    connect(wat, SIGNAL(New()), this, SIGNAL(updD()));
    connect(wat, SIGNAL(New()), this, SLOT(pushV()));

    t1->setGeometry(100, 10, 30, 20);
    l1->setGeometry(130, 10, 40, 20);
    l2->setGeometry(170, 10, 40, 20);
    l3->setGeometry(210, 10, 40, 20);

    l1->setAlignment(Qt::AlignHCenter);
    l2->setAlignment(Qt::AlignHCenter);
    l3->setAlignment(Qt::AlignHCenter);

    t1->setText("T = ");

    save = new QPushButton(this);
    save->setGeometry(20, 45, 150, 25);
    save->setText("Сохранить");
    save->setStyleSheet("QPushButton { border-radius: 10px; border: 0px; background-color: white; color: black; } QPushButton:hover { border-radius: 5px; }");
    connect(save, SIGNAL(clicked()), this, SLOT(saveF()));

    load = new QPushButton(this);
    load->setGeometry(180, 45, 150, 25);
    load->setText("Загрузить");
    load->setStyleSheet("QPushButton { border-radius: 10px; border: 0px; background-color: white; color: black; } QPushButton:hover { border-radius: 5px; }");
    connect(load, SIGNAL(clicked()), this, SLOT(openF()));

    plus = new QPushButton(this);
    plus->setGeometry(160, 100, 30, 30);
    plus->setIcon(QPixmap(":/new/img/plus"));
    plus->setIconSize(QSize(30, 30));
    plus->show();

    connect(plus, SIGNAL(clicked()), this, SLOT(AddF()));

    x = 10;
    y = 100;
    co = 0;

    pushV();
}

inp::~inp()
{
    delete save;
    delete load;
    for (int i = 0; i < co; ++i)
        delete f[i];
    delete t1;
    delete l1;
    delete l2;
    delete l3;
}

void inp::AddF()
{
    f[co] = new Form(this, x, y - 10, co);
    f[co]->setStyleSheet("QWidget { background-color: #000; border: 1px solid white; border-radius: 5px; } QLabel { font-size: 10pt; border: 0px; }");
    connect(f[co], SIGNAL(Clicked(int)), this, SLOT(DelF(int)));
    y += 90;
    co++;
    plus->setGeometry(160, 100 + 90*co, 30, 30);
}

void inp::DelF(int count)
{
    Form* del = f[count];
    co--;
    for (int i = count; i < co; ++i) {
        f[i] = f[i + 1];
        f[i]->count--;
    }

    for (int i = count; i < co; ++i)
        f[i]->setGeometry(10, 90 + 90*i, 320, 80);

    y -= 90;
    plus->setGeometry(160, 100 + 90*co, 30, 30);

    delete del;
}

void inp::saveF()
{
    QString name = QFileDialog::getSaveFileName();
    QFile file(name);
    if (file.open(QIODevice::WriteOnly)) {
        QTextStream out(&file);
        out << co << endl;
        for (int i = 0; i < co; ++i) {
            out << f[i]->a1->text() << ' ' << f[i]->b1->text() << ' ' << f[i]->c1->text() << endl;
            out << f[i]->a2->text() << ' ' << f[i]->b2->text() << ' ' << f[i]->c2->text() << endl;
            out << f[i]->a3->text() << ' ' << f[i]->b3->text() << ' ' << f[i]->c3->text() << endl;
            out << f[i]->r->text() << ' ' << f[i]->g->text() << ' ' << f[i]->b->text() << endl;
        }
        file.close();
    }
}

void inp::openF()
{
    QString name = QFileDialog::getOpenFileName();
    QFile file(name);
    if (file.open(QIODevice::ReadOnly)) {

        for (int i = 0; i < co; ++i)
            delete f[i];

        QTextStream in(&file);

        in >> co;
        y = 100;
        QString s;
        for (int i = 0; i < co; ++i) {

            f[i] = new Form(this, x, y - 10, i);
            f[i]->setStyleSheet("QWidget { background-color: #000; border: 1px solid white; border-radius: 5px; } QLabel { font-size: 10pt; border: 0px; }");
            connect(f[i], SIGNAL(Clicked(int)), this, SLOT(DelF(int)));
            y += 90;
            f[i]->show();

            in >> s;
            f[i]->a1->setText(s);
            in >> s;
            f[i]->b1->setText(s);
            in >> s;
            f[i]->c1->setText(s);

            in >> s;
            f[i]->a2->setText(s);
            in >> s;
            f[i]->b2->setText(s);
            in >> s;
            f[i]->c2->setText(s);

            in >> s;
            f[i]->a3->setText(s);
            in >> s;
            f[i]->b3->setText(s);
            in >> s;
            f[i]->c3->setText(s);

            in >> s;
            f[i]->r->setText(s);
            in >> s;
            f[i]->g->setText(s);
            in >> s;
            f[i]->b->setText(s);
        }
        plus->setGeometry(160, 100 + 90*co, 30, 30);

        emit updD();
        file.close();
    }
}

void inp::pushV()
{
    l1->setText(QString::number(wat->view.x, 'f', 2));
    l2->setText(QString::number(wat->view.y, 'f', 2));
    l3->setText(QString::number(wat->view.z, 'f', 2));
}

void inp::paintEvent(QPaintEvent*)
{
    QPainter p;
    p.begin(this);
    p.setPen(QPen(Qt::white));
    p.drawLine(20, 80, 330, 80);
    p.drawLine(20, 83, 330, 83);
    p.end();
}

void inp::keyPressEvent(QKeyEvent* event)
{
    switch (event->key()) {
        case Qt::Key_Return:
            wat->view.x = this->l1->text().toDouble();
            wat->view.y = this->l2->text().toDouble();
            wat->view.z = this->l3->text().toDouble();

            emit updD();
            break;
        case Qt::Key_Up:
            if (!wat->vec) {
                wat->vec = 1;
                wat->start();
            }
            break;
        case Qt::Key_Down:
            if (!wat->vec) {
                wat->vec = 2;
                wat->start();
            }
            break;
        case Qt::Key_Right:
            if (!wat->vec) {
                wat->vec = 3;
                wat->start();
            }
            break;
        case Qt::Key_Left:
            if (!wat->vec) {
                wat->vec = 4;
                wat->start();
            }
            break;
    }
}

void inp::keyReleaseEvent(QKeyEvent* event)
{
    switch (event->key()) {
        case Qt::Key_Up:
            if (wat->vec == 1) {
                wat->vec = 0;
            }
            break;
        case Qt::Key_Down:
            if (wat->vec == 2) {
                wat->vec = 0;
            }
            break;
        case Qt::Key_Right:
            if (wat->vec == 3) {
                wat->vec = 0;
            }
            break;
        case Qt::Key_Left:
            if (wat->vec == 4) {
                wat->vec = 0;
            }
            break;
    }
}
