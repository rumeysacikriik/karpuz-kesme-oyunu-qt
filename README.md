# karpuz_kesme_oyunu_qt

C++ programlama dili ve Qt Framework (QtWidgets) altyapısı kullanılarak geliştirilmiş, nesne yönelimli programlama (OOP) prensiplerine dayalı interaktif bir masaüstü oyun projesidir.

## Projenin Amacı ve Konusu
Bu proje; masaüstü uygulama geliştirmede arayüz bileşenlerinin dinamik yönetimini, asenkron zamanlayıcı süreçlerini ve kullanıcı etkileşimlerini (event handling) simüle etmek amacıyla tasarlanmıştır. Oyuncular, belirli bir süre kısıtı altında ekranda dinamik olarak beliren ve hareket eden karpuz nesnelerini yakalayarak en yüksek skoru elde etmeye çalışırlar.

---

## Teknik Altyapı & Yazılım Mimarisi
Proje, Qt bileşenlerinin modüler yapısı ve sinyal-slot (Signal-Slot) mekanizması üzerine inşa edilmiştir:

* **Asenkron Zaman Yönetimi (QTimer):** Oyunda üç farklı asenkron zamanlayıcı (timer) eşzamanlı çalışır. `kver_timer` belirli aralıklarla yeni karpuz nesneleri üretirken, `karpal_timer` nesnelerin ekrandaki hareket ivmesini kontrol eder, `snazalt` ise oyunun genel süresini (30 saniye) yönetir.
* **Nesne Yönelimli Programlama & Dinamik Bellek:** Ekrana gelen her karpuz objesi, dinamik olarak türetilen `QPushButton` nesnelerinden oluşur ve bu nesneler `QList` dizilerinde (`karplist` ve `gidenkarplist`) saklanarak bellek üzerinde anlık yönetilir.
* **Kalıcı Veri Yönetimi (I/O Operations):** Oyun sona erdiğinde, elde edilen skor `QStandardPaths` kullanılarak kullanıcının belgeler dizini altında `skorlar.txt` dosyasına kaydedilir. Dosya akış mekanizması (`QFile` ve `QTextStream`), geçmiş skorları tarayarak oyuncuya anlık olarak o ana kadar ulaştığı "En Yüksek Skor" bilgisini dinamik olarak sunar.
* **Kaynak Yönetimi (Qt Resource System):** Oyunda kullanılan arka plan görselleri ve oyun içi grafik materyalleri, projenin taşınabilirliğini kolaylaştırmak adına `ek.qrc` kaynak yönetim sistemi üzerinden entegre edilmiştir.

---

## Tasarım ve Kullanıcı Deneyimi (UI/UX)
* **Tam Ekran Odaklanma:** Oyun, kullanıcının dikkatini dağıtacak dış etkenleri minimuma indirmek amacıyla tam ekran (`showFullScreen`) modunda başlatılır.
* **Görsel Hiyerarşi:** Kalan süre ve kesilen karpuz sayıları, arayüz üzerinde büyük ve kontrastı yüksek fontlarla konumlandırılarak kullanıcının oyun esnasında durumunu kolayca takip edebileceği net bir skor paneli tasarımı sunulmuştur.
