#include "form.h"

Form::Form(QWidget* parent, int x, int y, int co) : QWidget(parent)
{
    setParent(parent);
    setGeometry(x, y, 320, 80);
    this->show();
    count = co;

    t1 = new QLabel(this);
    t1->setGeometry(40, 10, 20, 20);
    t1->setText("t1:");
    t1->show();

    t2 = new QLabel(this);
    t2->setGeometry(40, 30, 20, 20);
    t2->setText("t2:");
    t2->show();

    t3 = new QLabel(this);
    t3->setGeometry(40, 50, 20, 20);
    t3->setText("t3:");
    t3->show();

    a1 = new QLineEdit(this);
    b1 = new QLineEdit(this);
    c1 = new QLineEdit(this);

    a1->setGeometry(60, 10, 30, 20);
    b1->setGeometry(90, 10, 30, 20);
    c1->setGeometry(120, 10, 30, 20);

    a1->setText("0");
    b1->setText("0");
    c1->setText("0");

    a1->setAlignment(Qt::AlignHCenter);
    b1->setAlignment(Qt::AlignHCenter);
    c1->setAlignment(Qt::AlignHCenter);

    a1->show();
    b1->show();
    c1->show();

    a2 = new QLineEdit(this);
    b2 = new QLineEdit(this);
    c2 = new QLineEdit(this);

    a2->setGeometry(60, 30, 30, 20);
    b2->setGeometry(90, 30, 30, 20);
    c2->setGeometry(120, 30, 30, 20);

    a2->setText("0");
    b2->setText("0");
    c2->setText("0");

    a2->setAlignment(Qt::AlignHCenter);
    b2->setAlignment(Qt::AlignHCenter);
    c2->setAlignment(Qt::AlignHCenter);

    a2->show();
    b2->show();
    c2->show();

    a3 = new QLineEdit(this);
    b3 = new QLineEdit(this);
    c3 = new QLineEdit(this);

    a3->setGeometry(60, 50, 30, 20);
    b3->setGeometry(90, 50, 30, 20);
    c3->setGeometry(120, 50, 30, 20);

    a3->setText("0");
    b3->setText("0");
    c3->setText("0");

    a3->setAlignment(Qt::AlignHCenter);
    b3->setAlignment(Qt::AlignHCenter);
    c3->setAlignment(Qt::AlignHCenter);

    a3->show();
    b3->show();
    c3->show();

    r = new QLineEdit(this);
    g = new QLineEdit(this);
    b = new QLineEdit(this);

    r->setGeometry(190, 30, 30, 20);
    g->setGeometry(220, 30, 30, 20);
    b->setGeometry(250, 30, 30, 20);

    r->setText("255");
    g->setText("255");
    b->setText("255");

    r->setAlignment(Qt::AlignHCenter);
    g->setAlignment(Qt::AlignHCenter);
    b->setAlignment(Qt::AlignHCenter);

    r->show();
    g->show();
    b->show();

    rgb = new QLabel(this);
    rgb->setGeometry(290, 25, 30, 30);
    rgb->setStyleSheet(QString("QLabel{background-color:rgb(%1,%2,%3);}").arg(255).arg(255).arg(255));
    rgb->show();

    connect(r, SIGNAL(textChanged(QString)), this, SLOT(color()));
    connect(g, SIGNAL(textChanged(QString)), this, SLOT(color()));
    connect(b, SIGNAL(textChanged(QString)), this, SLOT(color()));

    minus = new QPushButton(this);
    minus->setGeometry(10, 10, 20, 60);
    minus->setText(" - ");
    minus->setStyleSheet(" QPushButton { font-size: 16pt; border-radius: 5px; border: 0px solid white; background-color: #000; color: white; } QPushButton:hover { border-radius: 3px; border: 0px; background-color: white; color: #000; } ");
    minus->show();

    connect(minus, SIGNAL(clicked()), this, SLOT(pass()));
}

void Form::color()
{
    rgb->setStyleSheet(QString("QLabel { background-color: rgb(%1, %2, %3) }").arg(r->text()).arg(g->text()).arg(b->text()));
}

Form::~Form() {
    delete a1;
    delete b1;
    delete c1;
    delete t1;
    delete a2;
    delete b2;
    delete c2;
    delete t2;
    delete a3;
    delete b3;
    delete c3;
    delete t3;
    delete r;
    delete g;
    delete b;
    delete rgb;
    delete minus;
}

void Form::pass() {
    emit Clicked(count);
}

void Form::paintEvent(QPaintEvent *event)
{
    QPainter p;
    p.begin(this);
    p.setPen(QPen(Qt::white));
    p.drawLine(10, 79, 320, 79);
    p.end();
}
