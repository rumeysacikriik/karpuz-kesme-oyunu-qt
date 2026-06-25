//rümeysa çıkrık-23100011027
#ifndef DIALOG_H
#define DIALOG_H
#include<QDialog>
#include<QString>
#include<QFile>
#include <QMessageBox>
#include <QTimer>
#include <QPushButton>
#include <QLabel>
#include <QList>
#include <iostream>
#include<QStandardPaths>
#include<QRandomGenerator>

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

private slots:
    void karpkes();//karpuz kesme slotum fonskiyonların icine koyacagim

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private:
    Ui::Dialog *ui;

    QLabel *back=new QLabel(this);
    void kgoster();//karpuz ekrana ciksin
    void sndus();// kalan zamani gostersin
    void karpdus();//karpuz ekrandan kaysin
    QList<QPushButton*>karplist;//kesilen karpuz listesi
    QList<QPushButton*>gidenkarplist;//kesilemeyen karp listesi
    int keskarpp=0,gidkarpp=0,sure=30;//kesilenkarpuz, kacankarpuz,sure
    QTimer *snazalt=new QTimer(this);//saniye azaltmak icin kullanacagim
    QTimer *karpal_timer=new QTimer(this);
    QTimer *kver_timer=new QTimer(this);

    QString karpuz="karpuz";//kesilince meyveyi kesik karpuz olarak atayacagız
};



#endif // DIALOG_H
