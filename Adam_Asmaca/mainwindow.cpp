#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSqlQuery>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QSqlError>
#include <QSqlRecord>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    veritabaniBaglan();

    model = new QSqlTableModel(this, db);
    model->setTable("kelime");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();
    ui->tableView->setModel(model);

    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);

    // Adam parçaları (önceden görünmez)
    adamParcalari = {
        ui->lblYatay,
        ui->lblDik,
        ui->lblCember,
        ui->lblSolKol,
        ui->lblSagKol,
        ui->lblSolBacak,
        ui->lblSagBacak
    };

    for(auto p : adamParcalari)
        p->setVisible(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

//db
void MainWindow::veritabaniBaglan()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    //db.setDatabaseName("kelimeler.db");

    //if(!db.open())
        //QMessageBox::critical(this,"Hata","Veritabanı Açılmadı!");

    db.setDatabaseName(QCoreApplication::applicationDirPath() + "/kelimeler.db");

    if(!db.open())
    {
        QMessageBox::critical(this,"Hata", db.lastError().text());
        return;
    }

    QMessageBox::information(this,"DB",
                             "Açılan DB yolu:\n" + db.databaseName());
}

//oyun
void MainWindow::on_btnBasla_clicked()
{

    oyunuSifirla();

    int toplam = model->rowCount();
    if(toplam == 0)
    {
        QMessageBox::warning(this,"Uyarı","Veritabanında kelime yok!");
        return;
    }

    int rastgeleSatir = QRandomGenerator::global()->bounded(toplam);
    gizliKelime = model->data(model->index(rastgeleSatir,1)).toString().toLower();

    //gorunenKelime = "";
    gorunenKelime.clear();
    for(int i=0;i<gizliKelime.length();i++)
        gorunenKelime += "_ ";

    ui->lblKelime->setText(gorunenKelime);
}

void MainWindow::oyunuSifirla()
{
    hataSayisi = 0;
    tahminEdilenler.clear();

    ui->txtHarf->clear();
    ui->listWidget->clear();

    for(auto p : adamParcalari)
        p->setVisible(false);
}

void MainWindow::on_btnHarfTahmin_clicked()
{
    QString harf = ui->txtHarf->text().toLower();
    ui->txtHarf->clear();

    if(harf.isEmpty() || tahminEdilenler.contains(harf))
        return;

    //tahminEdilenler.append(harf);
    tahminEdilenler << harf;
    ui->listWidget->addItem(harf);

    bool bulundu = false;
    QString yeniGorunum;
    //QString yeniGorunum = "";
    for(int i=0;i<gizliKelime.length();i++)
    {
        if(gizliKelime[i] == harf)
        {
            yeniGorunum += harf + " ";
            bulundu = true;
        }
        else
        {
            yeniGorunum += gorunenKelime.mid(i*2,2);
        }
    }

    gorunenKelime = yeniGorunum;
    ui->lblKelime->setText(gorunenKelime);

    if(!bulundu)
    {
        adamCiz();
    }

    kazandiMi();
}

void MainWindow::adamCiz()
{
    if(hataSayisi < adamParcalari.size())
    {
        adamParcalari[hataSayisi]->setVisible(true);
        hataSayisi++;
    }

    if(hataSayisi == adamParcalari.size())
    {
        QMessageBox::information(this,"Adam Asmaca","OYUN BİTTİ");
    }
}

void MainWindow::kazandiMi()
{
    if(!gorunenKelime.contains("_"))
    {
        QMessageBox::information(this,"Adam Asmaca","TEBRİKLER KAZANDINIZ!!!");
    }
}

//kelime yöntemi

void MainWindow::on_btnEkle_clicked()
{
    QString kelime = ui->txtKelime->text().trimmed();

    if(kelime.isEmpty()) return;

    QSqlQuery q(db);
    q.prepare("INSERT INTO kelime (isim) VALUES (:isim)");
    q.bindValue(":isim", kelime);

    if(!q.exec())
    {
        //QMessageBox::warning(this,"Hata","Kelime eklenemedi!");
        //return;
        QMessageBox::critical(
            this,
            "SQL Hatası",
            q.lastError().text()
            );
        return;
    }

    model->select();
    ui->txtKelime->clear();
}

void MainWindow::on_btnSil_clicked()
{
    if(!ui->tableView->currentIndex().isValid()) return;

    int row = ui->tableView->currentIndex().row();
    model->removeRow(row);
    model->submitAll();
    model->select();

    ui->txtKelime->clear();
}

void MainWindow::on_btnDegistir_clicked()
{
    if(!ui->tableView->currentIndex().isValid()) return;

    QString yeniKelime = ui->txtKelime->text().trimmed();
    if(yeniKelime.isEmpty()) return;

    int row = ui->tableView->currentIndex().row();
    model->setData(model->index(row,1), yeniKelime);
    model->submitAll();
    model->select();
}

void MainWindow::on_tableView_clicked(const QModelIndex &index)
{
    QString secilenKelime = model->data(model->index(index.row(),1)).toString();
    ui->txtKelime->setText(secilenKelime);
}


