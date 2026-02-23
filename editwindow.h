#ifndef EDITWINDOW_H
#define EDITWINDOW_H

#include <QObject>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QDate>
#include <QDir>
#include "ctbcodec.h"
#include <QVBoxLayout>
#include <QJsonArray>
class editwindow : public QWidget
{
    Q_OBJECT
public:
    explicit editwindow(QWidget *parent= nullptr, QString file=nullptr,QString category=nullptr);
    QLineEdit *categoryname;
    QLineEdit *title;
    QLineEdit *date;
    QPushButton *save;
    QPushButton *back;
    QLineEdit *lastdate;
    QTextEdit *textzone;
    bool alreadysaved;
    QString loadfile();
    void savefile();
signals:
    void backtoprevious();
};

#endif // EDITWINDOW_H
