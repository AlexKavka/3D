#ifndef FORM_H
#define FORM_H

#include <QWidget>
#include <QPushButton>
#include <QRadioButton>
#include <QLineEdit>
#include <QPainter>
#include <QLabel>

class Form : public QWidget
{
    Q_OBJECT
public:
    Form(QWidget* parent, int x, int y, int c);
    ~Form();
    int count;
    QPushButton *minus;
    QLineEdit *a1, *b1, *c1, *a2, *b2, *c2, *a3, *b3, *c3;
    QLineEdit *r, *g, *b;
    QLabel *t1, *t2, *t3, *rgb;

private slots:
    void pass();
    void color();

signals:
    void Clicked(int);

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif // FORM_H
