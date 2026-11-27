# CPU Süreç Zamanlayıcı Simülasyonu (C)

Bu proje, işletim sistemlerinde işlemci (CPU) zamanlama algoritmalarının çalışma mantığını simüle eden ve performanslarını karşılaştıran bir C konsol uygulamasıdır.
Program; **FCFS (First Come First Served)**, **Kesintisiz SJF (Shortest Job First)** ve **Tur Tabanlı Round Robin (RR)** algoritmalarını aynı süreç veri seti üzerinde çalıştırarak Gantt şemalarını, süreç metriklerini ve bağlam değişimi sayılarını üretir.

## Teknik Kısıtlar ve Tasarım İlkeleri
* **Standart Kütüphane:** Yalnızca `<stdio.h>` kullanılmıştır.
* **Veri Yapısı:** `struct` ve dinamik bellek yönetimi (`malloc`/`free`) kullanılmadan, sabit boyutlu paralel diziler (`MAX_SUREC = 50`) ile veri saklanır.
* **Gantt Şeması:** Her satırda en fazla `GANTT_SATIR_BLOK` (6) blok olacak şekilde `static` lokal sayaç ile biçimlendirilir.
* **Bellek ve Kapsam:** Global simülasyon durumu, `const` salt okunur dizi parametreleri ve pointer ile çoklu değer döndürme yaklaşımları uygulanmıştır.

## Derleme ve Çalıştırma

GCC derleyicisi ile tüm uyarılar açık şekilde derlemek için:

```bash
gcc -Wall -Wextra -o cpu_zamanlayici main.c
./cpu_zamanlayici
