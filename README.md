# ForestFireOptimizer 2.0

**ForestFireOptimizer**, orman yangını müdahale senaryolarında bir merkezden hareket ederek belirlenen yangın bölgelerinin tamamını ziyaret eden en kısa kapalı rotayı hesaplamak amacıyla geliştirilmiş C++17 tabanlı bir rota optimizasyonu projesidir.

Proje; graf teorisi, en kısa yol algoritmaları ve dinamik programlama kullanarak yangın müdahale rotalarının modellenmesini ve farklı optimizasyon yaklaşımlarının karşılaştırılmasını sağlar.

## Özellikler

- CSV dosyalarından graf ve yangın verilerinin okunması
- Ağırlıklı ve yönsüz graf yapısı
- 28 düğümlü örnek ağ:
  - 1 başlangıç merkezi (B0)
  - 19 yangın bölgesi (B1–B19)
  - 8 ara geçiş noktası (T1–T8)
- Floyd–Warshall ile tüm düğümler arasındaki en kısa yolların hesaplanması
- Held-Karp algoritmasıyla optimal kapalı rotanın bulunması
- Nearest Neighbor algoritmasıyla alternatif rota oluşturulması
- Algoritmaların mesafe bazında karşılaştırılması
- Tahmini yakıt, su ve müdahale süresi hesaplamaları
- CSV verileri için temel doğrulama kontrolleri
- Ulaşılamayan yangın bölgelerinin tespit edilmesi

## Kullanılan Teknolojiler

| Teknoloji | Kullanım |
|---|---|
| C++17 | Ana programlama dili |
| STL | Vector, String, Algorithm |
| CSV | Veri saklama ve okuma |
| Floyd–Warshall | En kısa yollar |
| Held-Karp DP | Optimal rota |
| Nearest Neighbor | Alternatif rota |

## Proje Yapısı

```text
ForestFireOptimizer/
│
├── Data/
│   ├── nodes.csv
│   └── edges.csv
│
├── Models.h
│
├── CsvDataLoader.h
├── CsvDataLoader.cpp
│
├── Graph.h
├── Graph.cpp
│
├── RouteOptimizer.h
├── RouteOptimizer.cpp
│
├── main.cpp
└── README.md
```

## Algoritmalar

### 1. Floyd–Warshall

Graf içerisindeki bütün düğüm çiftleri arasındaki en kısa mesafeleri hesaplar.

Zaman karmaşıklığı:

`O(V³)`

Burada V, graf içerisindeki toplam düğüm sayısıdır.

### 2. Held-Karp Dynamic Programming

Başlangıç merkezinden hareket ederek bütün yangın bölgelerini birer kez ziyaret eden ve başlangıç noktasına dönen optimal rotayı hesaplar.

Zaman karmaşıklığı:

`O(k² × 2ᵏ)`

Bellek karmaşıklığı:

`O(k × 2ᵏ)`

Burada k, yangın bölgesi sayısıdır.

### 3. Nearest Neighbor

Mevcut konumdan henüz ziyaret edilmemiş en yakın yangın bölgesini seçerek bir rota oluşturur.

Held-Karp algoritmasından farklı olarak optimal sonuç garantisi vermez. Bu nedenle performans karşılaştırmasında kullanılır.

## Veri Dosyaları

### nodes.csv

Düğümlerin özelliklerini saklar.

| Alan | Açıklama |
|---|---|
| id | Düğüm kimliği |
| name | Düğüm adı |
| type | BASE, FIRE veya TRANSIT |
| severity | Yangın şiddeti (0–5) |
| x, y | Şematik koordinatlar |
| water_per_severity | Şiddet başına su ihtiyacı |
| time_per_severity | Şiddet başına müdahale süresi |

### edges.csv

Graf içerisindeki bağlantıları ve mesafeleri saklar.

| Alan | Açıklama |
|---|---|
| from | Başlangıç düğümü |
| to | Hedef düğüm |
| distance | Bağlantı mesafesi (km) |

Graf yönsüz olarak modellenmiştir. Her bağlantı iki yönde de kullanılabilir.

## Kurulum ve Çalıştırma

1. Visual Studio 2022'yi açın.
2. C++ Console Application projesi oluşturun.
3. Kaynak kodlarını proje yapısına uygun şekilde ekleyin.
4. `Data` klasörünü proje dizinine yerleştirin.
5. `nodes.csv` ve `edges.csv` dosyalarını `Data` klasörüne koyun.
6. Proje özelliklerinden C++ Language Standard değerini ISO C++17 olarak ayarlayın.
7. Debugging → Working Directory değerini aşağıdaki şekilde ayarlayın:

```text
$(ProjectDir)
```

8. Projeyi derleyip çalıştırın.

## Örnek Çalıştırma Sonuçları

Mevcut örnek veri setiyle elde edilen sonuç:

| Metrik | Sonuç |
|---|---:|
| Toplam düğüm | 28 |
| Yangın bölgesi | 19 |
| Bağlantı | 43 |
| Optimal rota mesafesi | 563 km |
| Tahmini yakıt | 337.80 L |
| Tahmini su | 56.000 L |
| Tahmini müdahale süresi | 672 dakika |

Bu veri setinde Nearest Neighbor algoritması da 563 km sonuç vermiştir. Bu durum, ilgili örnek ağda sezgisel algoritmanın Held-Karp tarafından bulunan mesafeye ulaşabildiğini gösterir.

## Model Varsayımları ve Sınırlamalar

Bu proje eğitim ve algoritma gösterimi amacıyla hazırlanmış bir simülasyondur.

- Mesafeler örnek graf verileridir.
- Yakıt tüketimi 0,60 L/km varsayımıyla hesaplanır.
- Su ihtiyacı yangın şiddeti başına 1.000 L olarak modellenir.
- Müdahale süresi yangın şiddeti başına 12 dakika olarak modellenir.
- Koordinatlar coğrafi konum değil, şematik gösterim amacı taşır.
- Gerçek hava koşulları, rüzgâr, arazi yapısı, uçuş güvenliği ve yangının zamana bağlı yayılması modellenmemektedir.

Bu nedenle sonuçlar gerçek yangın müdahale operasyonlarında doğrudan kullanılmamalıdır.

## Geliştirme Hedefleri

- Dinamik simülasyon parametreleri
- Daha gelişmiş yangın yayılım modeli
- Farklı rota optimizasyon algoritmalarının eklenmesi
- Grafiksel rota görselleştirmesi
- Daha kapsamlı veri doğrulama
- Farklı ağ büyüklüklerinde algoritma performans karşılaştırması

## License

MIT License
