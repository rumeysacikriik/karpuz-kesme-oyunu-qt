//rümeysa çıkrık-23100011027
#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    back->setStyleSheet("border-image:url(:/ekdosya/back.jpg);");
    back->setGeometry(0,100,1600,1200);
    kver_timer->start(375);
    connect(kver_timer,&QTimer::timeout,this,&Dialog::kgoster);
    karpal_timer->start(16);
    connect(karpal_timer,&QTimer::timeout,this,&Dialog::karpdus);
    snazalt->start(1000);
    connect(snazalt,&QTimer::timeout,this,&Dialog::sndus);
    ui->s->setText(QString::number(sure));
    this->showFullScreen();
}

Dialog::~Dialog()
{
    delete ui;
}
void Dialog::kgoster()
{
    QFile yer(":/ekdosya/kon/konumlar.txt");
    if(!yer.open(QIODevice::ReadOnly))
    {
        QMessageBox::critical(this,"Hata!!",yer.errorString());
        return;
    }

    QTextStream stream(&yer);
    QList<QString> yerlist=stream.readAll().split("\r\n");
    int randkarpuz=rand()%yerlist.count();
    QPushButton* karpuz=new QPushButton(this);
    karpuz->setStyleSheet("border-image:url(:/ekdosya/1.png);");
    connect(karpuz,SIGNAL(clicked()),this,SLOT(karpkes()));
    karpuz->setGeometry(yerlist[randkarpuz].split(" ")[0].toInt(),yerlist[randkarpuz].split(" ")[1].toInt(),80,80);
    karplist.push_back(karpuz);
    karpuz->show();
    yer.close();
}

void Dialog::karpdus(){
    int listuzun=karplist.count();
    int i;
    for(i=0;i<listuzun;i++){
        if(karplist[i]->y()>=750){
            gidkarpp++;
            ui->gidkarp->setText(QString::number(gidkarpp));
            gidenkarplist.push_back(karplist[i]);
        }
        else
            karplist[i]->setGeometry(karplist[i]->x(),karplist[i]->y()+2,karplist[i]->width(),karplist[i]->height());
    }

    for (QPushButton* kackarp: gidenkarplist) {
        karplist.removeOne(kackarp);
        kackarp->deleteLater();
    }
    gidenkarplist.clear();
}
void Dialog::karpkes()
{
    ++keskarpp;
    ui->keskarp->setText(QString::number(keskarpp));

    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QPushButton* kkes = new QPushButton(this);
    kkes->setGeometry(btn->geometry());

    if (btn->styleSheet().contains("1.png")) {
        kkes->setStyleSheet("border-image:url(:/ekdosya/2.png);");
    }
    kkes->setGeometry(btn->x(),btn->y(),115,110);
    karplist.removeOne(btn);
    btn->deleteLater();
    kkes->show();

    QTimer* kesilenk_timer = new QTimer(this);
    kesilenk_timer->setSingleShot(true);
    kesilenk_timer->start(1000);

    connect(kesilenk_timer, &QTimer::timeout, kkes, &QPushButton::deleteLater);
}
void Dialog::sndus()
{
    --sure;
    ui->s->setText(QString::number(sure));

    if (sure > 0) return;

    kver_timer->stop();
    karpal_timer->stop();
    snazalt->stop();

    const QString skorDosyaYolu = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/skorlar.txt";
    QFile skorDosyasi(skorDosyaYolu);

    if (!skorDosyasi.open(QIODevice::ReadWrite | QIODevice::Text)) {
        QMessageBox::critical(this, "Dosya Hatası", "Dosya: " + skorDosyasi.fileName() + "\nHata: " + skorDosyasi.errorString());
        return;
    }

    QTextStream stream(&skorDosyasi);
    const QStringList skorliste = stream.readAll().split('\n', Qt::SkipEmptyParts);

    int enyuksekskor = 0;
    for (const QString& skor : skorliste) {
        bool ok;
        int sayi = skor.toInt(&ok);
        if (ok && sayi > enyuksekskor) {
            enyuksekskor = sayi;
        }
    }

    skorDosyasi.seek(skorDosyasi.size());
    QTextStream streamm(&skorDosyasi);
    streamm << QString::number(keskarpp) << "\n";
    skorDosyasi.close();

    const QString bilgi =
        QString("Toplam kesilen karpuz sayısı: %1\nKaçan karpuz sayısı: %2\nEn yüksek skor: %3")
            .arg(keskarpp).arg(gidkarpp).arg(enyuksekskor);

    QString baslik;
    if (keskarpp > enyuksekskor) {
        baslik = "Tebrikler!Maksimum skor sizde!";
    } else {
        baslik = "Bilgilendirme:Oyun bitti.";
    }

    if (QMessageBox::information(this, baslik, bilgi, QMessageBox::Ok) == QMessageBox::Ok) {
        close();
    }
}

