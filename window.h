#ifndef WINDOW_H
#define WINDOW_H

#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>

#include "inp.h"
#include "graphic.h"

QT_BEGIN_NAMESPACE
namespace Ui { class window; }
QT_END_NAMESPACE

class window : public QWidget
{
    Q_OBJECT

public:
    window(QWidget *parent = nullptr);
    ~window();

    Graphics* g;
    inp* in;

private:
    Ui::window *ui;

private slots:
    void updateData();
    void updateView();
    void next();

protected:
    void resizeEvent(QResizeEvent*) override;

signals:
    void Resize(QWidget*);
};
#endif // WINDOW_H
