# Qt Adam Asmaca (SQL Entegreli)

Bu proje, C++ ve Qt Framework kullanılarak geliştirilmiş, **SQLite** veritabanı destekli bir Adam Asmaca oyunudur. Klasik oyun mantığının yanı sıra, kullanıcının kendi kelime kütüphanesini yönetebileceği tam kapsamlı bir **Kelime Yönetim Paneli** içermektedir.

---

## Oyunun İşleyişi ve Mantığı

- **Dinamik Kelime Seçimi:** Oyun, SQLite veritabanındaki kelime tablosundan rastgele bir kelime seçerek başlar.
- **Harf Tahmin Sistemi:** Kullanıcı girdiği harfin kelime içinde olup olmadığını kontrol eder. Tahmin edilen harfler bir listede saklanır ve mükerrer girişler engellenir.
- **Görsel Adam Çizimi:** Her hatalı tahminde, arayüzdeki adam parçaları (kafa, kollar, bacaklar vb.) sırayla görünür hale getirilir (`setVisible`).
- **Kazanma/Kaybetme Senaryosu:** Kelimenin tamamı maskeden kurtulduğunda veya can hakları bittiğinde kullanıcıya bilgilendirme mesajı (QMessageBox) gösterilir.

---

## Teknik Özellikler ve SQL Entegrasyonu

Bu projeyi diğerlerinden ayıran en önemli özellik, **QSqlTableModel** ve **QSqlQuery** kullanılarak yapılan veritabanı işlemleridir:

- **CRUD İşlemleri:** Uygulama içinden veritabanına yeni kelime ekleme, seçili kelimeyi silme ve mevcut kelimeyi güncelleme işlemleri yapılabilmektedir.
- **Veritabanı Mimarisi:** `kelimeler.db` SQLite dosyası ile uygulama dizini üzerinden dinamik bağlantı kurulur.
- **Model/View Yapısı:** Kelimeler `QTableView` üzerinde listelenir ve `QSqlTableModel` ile veritabanı senkronize edilir.
- **Hata Yönetimi:** SQL bağlantı hataları ve sorgu hataları `QSqlError` ile yakalanarak kullanıcıya raporlanır.

---

## Nasıl Çalıştırılır?

1.  **Qt Creator** IDE'sini açın ve `.pro` dosyasını seçin.
2.  Projenin ana dizininde `kelimeler.db` dosyasının bulunduğundan emin olun.
3.  **Run (Ctrl + R)** butonuna basarak uygulamayı başlatın.

### Kullanım Rehberi
- **Oyun:** "Başla" butonuna basarak rastgele bir kelime getirin ve harf kutusundan tahminlerinizi yapın.
- **Yönetim:** Alt paneldeki tabloyu kullanarak kelime listenizi özelleştirebilirsiniz. Bir kelimeye tıklayarak ismini değiştirebilir veya silebilirsiniz.

---

## 📂 Proje Yapısı

```text

├── main.cpp          # Başlatıcı
├── mainwindow.cpp    # SQL bağlantısı, oyun mantığı ve CRUD işlemleri
├── mainwindow.h      # Veritabanı ve oyun değişkenleri
└── mainwindow.ui     # Kelime tablosu ve oyun ekranı tasarımı
├── kelimeler.db      # SQLite veritabanı dosyası-*bu dosyayı sizin oluşturmanız gerekli*
└── Adam_Asmaca.pro   # Qt proje ayarları
