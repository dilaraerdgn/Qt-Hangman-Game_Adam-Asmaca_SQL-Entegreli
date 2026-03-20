#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnBasla_clicked();
    void on_btnHarfTahmin_clicked();

    void on_btnEkle_clicked();
    void on_btnSil_clicked();
    void on_btnDegistir_clicked();
    void on_tableView_clicked(const QModelIndex &index);

private:
    Ui::MainWindow *ui;

    //veritabani
    QSqlDatabase db;
    QSqlTableModel *model;

    //oyun değişkenleri
    QString gizliKelime;
    QString gorunenKelime;
    QStringList tahminEdilenler;
    int hataSayisi=0;

    //Adam parçaları
    QList<QLabel*> adamParcalari;

    //Fonksiyonlar
    void veritabaniBaglan();
    void oyunuSifirla();
    void adamCiz();
    void kazandiMi();
    //void kelimeleriYukle();
};
#endif // MAINWINDOW_H
