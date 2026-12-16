# Malzeme Mühendisliği Isıl Deney Simülasyonu

**Bursa Teknik Üniversitesi — Bilgisayar Mühendisliği Bölümü**  
**Ders:** Algoritmalar ve Programlama (2026–2027 Güz Dönemi)  
**Öğrenci:** Koray Can Coşkun — 26360859063

---

## Proje Hakkında

Bu proje, bir malzeme mühendisinin laboratuvarda 8 farklı malzeme üzerinde gerçekleştirdiği 9 temel ısıl deneyi simüle eden, C dili ile geliştirilmiş konsol tabanlı bir uygulamadır. Program açılışta mühendisin adını ve laboratuvar sicil numarasını alır, seçilen her deney için sonuçları "deney tutanağı" biçiminde ekrana yazdırır ve her deney sonunda en yüksek ile en düşük sonucu veren malzemeleri belirler.

## Simüle Edilen Deneyler

1. **Isı Miktarı Deneyi:** Cismin sıcaklık değişimi için aldığı veya verdiği ısı miktarını ($Q$, J) hesaplar.
2. **Sıcaklık Değişimi Deneyi:** Verilen ısıya göre malzemenin sıcaklık değişimini ($\Delta T$, °C) hesaplar.
3. **Kütle Ölçüm Deneyi:** Girilen hacme göre her malzemenin kütlesini ($m$, kg) hesaplar.
4. **Isı Sığası Deneyi:** Özkütle ve özgül ısı verilerini birlikte kullanarak ısı sığasını ($C$, J/K) hesaplar.
5. **Boyca Uzama Deneyi:** Boyca uzamayı ($\Delta L$, mm) ve son boyu ($L$, m — 6 ondalık basamak) hesaplar.
6. **Hacimce Genleşme Deneyi:** $3\alpha$ katsayısı ile hacim değişimini ($\Delta V$, $\text{cm}^3$) hesaplar.
7. **Isı İletimi Deneyi:** Fourier yasasına göre birim zamanda geçen ısıyı ($P$, W) hesaplar.
8. **Isıtıcı Süresi Deneyi:** Elektrikli ısıtıcı ile gereken süreyi saniye ve dakika cinsinden hesaplar.
9. **Isıl Denge (Kalorimetre) Deneyi:** Su içine bırakılan malzemenin denge sıcaklığını ($T_{son}$, °C) hesaplar ve ısı alışverişi yönünü yorumlar.

## Kullanılan Malzemeler

Hesaplamalar aşağıdaki 8 malzeme için paralel diziler üzerinden aynı indis sırasıyla yapılır:
`Alüminyum`, `Bakır`, `Demir`, `Gümüş`, `Altın`, `Kurşun`, `Titanyum`, `Cam`

## Teknik Özellikler

* **Pointer Aritmetiği:** Dizi elemanlarına erişim yalnızca pointer aritmetiği (`*(c + i)`) ile yapılmıştır.
* **Dinamik Bellek Yönetimi:** Her deneyde 8 elemanlı sonuç dizisi `malloc` ile dinamik olarak ayrılır, `NULL` kontrolü yapılır ve işlem sonunda `free` ile serbest bırakılır.
* **Ortak Karşılaştırma Fonksiyonu:** En yüksek ve en düşük değerler tüm deneylerde ortak `enBuyukEnKucuk` fonksiyonu ile bulunur.
* **Girdi Doğrulama:** Negatif olamayacak büyüklükler ternary operatör (`?:`) ile pozitife çevrilir; sıfıra bölme (`m = 0`, `d = 0`, `P = 0`, `m1 = m2 = 0`) ve geçersiz menü seçimleri `while` döngüleri ile engellenir.
* **Oturum Özeti:** Menüden `0` seçilerek çıkış yapıldığında o oturumda gerçekleştirilen toplam deney sayısı ekrana yazdırılır.

## Derleme ve Çalıştırma

```bash
gcc avpproje.c -o avpproje.exe -lm
.\avpproje.exe
