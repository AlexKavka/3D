#ifndef INP_H
#define INP_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QPushButton>
#include <QKeyEvent>

#include "form.h"
#include "surface.h"
#include "watching.h"

class inp : public QWidget
{
    Q_OBJECT
public:
    inp(QWidget* parent);
    ~inp();
    Form* f[100];
    int x, y, co;

    QLabel* t1;

    QLineEdit* l1, *l2, *l3;

    QPushButton *save, *load, *plus;

    watching* wat;

private slots:
    void pushV();
    void openF();
    void saveF();
    void AddF();
    void DelF(int);
    void keyPressEvent(QKeyEvent* event);
    void keyReleaseEvent(QKeyEvent* event);

protected:
    void paintEvent(QPaintEvent*);

signals:
    void updD();
    void updV();
};

#endif // INP_H
