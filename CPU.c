#include <stdio.h>

#define MAX_SUREC 50
#define GANTT_SATIR_BLOK 6

/* --- Global Değişkenler --- */
int g_saat = 0; // CPU perspektifinden zamanı simüle ettiğimiz değişken
int g_baglam_degisimi = 0;
int g_son_surec = -1;

/* --- Fonksiyonlar --- */
void gantt_yaz(int surec_no, int basla, int bit);
void sistemi_sifirla(int n, int bitis_zamani[]);
int en_erken_gelis_bul(int n, const int gelis_zamani[], const int bitti[]);
void fcfs_calistir(int n, const int gelis_zamani[], const int cpu_suresi[], int bitis_zamani[]);
void sjf_calistir(int n, const int gelis_zamani[], const int cpu_suresi[], int bitis_zamani[]);
void rr_calistir(int n, const int gelis_zamani[], const int cpu_suresi[], int quantum, int bitis_zamani[]);
void ortalamalar(int n, const int gelis_zamani[], const int cpu_suresi[], const int bitis_zamani[], double *ort_bekleme, double *ort_donus);
double sonuc_yazdir(int n, const int gelis_zamani[], const int cpu_suresi[], const int bitis_zamani[]);
void karsilastir(double fcfs_bek, double sjf_bek, double rr_bek);

/*
 * Görev: Kullanıcıdan süreç verilerini okur, 3 algoritmayı sırayla çalıştırır
 *        ve sonuçları karşılaştırır.
 */
int main(void) {
    int surec, quantum, i;
    int gelis_zamani[MAX_SUREC];
    int cpu_suresi[MAX_SUREC];
    int bitis_zamani[MAX_SUREC];
    double fcfs_bek, sjf_bek, rr_bek;

    printf("Surec sayisini girin (1-%d): ", MAX_SUREC);
    if (scanf("%d", &surec) != 1 || surec < 1 || surec > MAX_SUREC) {
        printf("Gecersiz surec sayisi!\n");
        return 1;
    }

    for(i = 0; i < surec; i++){
        printf("P%d icin Gelis Zamani ve CPU Suresi: ", i + 1);
        scanf("%d %d", &gelis_zamani[i], &cpu_suresi[i]);
    }

    printf("Round Robin icin Zaman Dilimi (Quantum): ");
    scanf("%d", &quantum);
    if (quantum < 1) {
        printf("Gecersiz quantum degeri!\n");
        return 1;
    }

    fcfs_calistir(surec, gelis_zamani, cpu_suresi, bitis_zamani);
    fcfs_bek = sonuc_yazdir(surec, gelis_zamani, cpu_suresi, bitis_zamani);

    sjf_calistir(surec, gelis_zamani, cpu_suresi, bitis_zamani);
    sjf_bek = sonuc_yazdir(surec, gelis_zamani, cpu_suresi, bitis_zamani);

    rr_calistir(surec, gelis_zamani, cpu_suresi, quantum, bitis_zamani);
    rr_bek = sonuc_yazdir(surec, gelis_zamani, cpu_suresi, bitis_zamani);

    karsilastir(fcfs_bek, sjf_bek, rr_bek);

    return 0;
}

/* Görev: Gantt şemasına blok yazar, satırda en fazla GANTT_SATIR_BLOK kadar
 *        blok olmasını static lokal değişkenle kontrol eder ve bağlam değişimini sayar.
 *
 *        surec_no == 0 -> satırı kapatır ve sayacı sıfırlar.
 *        surec_no == -1 -> [BOS] bloğu yazar.
 *        surec_no > 0 -> [P(surec_no)] bloğu yazar.
 */
void gantt_yaz(int surec_no, int basla, int bit) {
    static int satirdaki_blok = 0;

    if (surec_no == 0){
        if (satirdaki_blok > 0) {
            printf("\n");
        }
        satirdaki_blok = 0;
        return;
    }

    if (surec_no == -1) {
        printf("[BOS %d-%d] ", basla, bit);
    } else {
        if (g_son_surec != -1 && g_son_surec != surec_no) {
            g_baglam_degisimi++;
        }
        g_son_surec = surec_no;
        printf("[P%d %d-%d] ", surec_no, basla, bit);
    }

    satirdaki_blok++;

    if(satirdaki_blok == GANTT_SATIR_BLOK) {
        printf("\n");
        satirdaki_blok = 0;
    }
}

/*
 * Görev: Her algoritma öncesinde global sayaçları, Gantt satır sayacını
 *        ve bitiş dizisini sıfırlar.
 */
void sistemi_sifirla(int n, int bitis_zamani[]) {
    g_saat = 0;
    g_baglam_degisimi = 0;
    g_son_surec = -1;

    gantt_yaz(0, 0, 0);

    for (int i = 0; i < n; i++) {
        bitis_zamani[i] = 0;
    }
}

// Görev: Henüz bitmemiş süreçler arasından en erken geliş zamanını bulur.

int en_erken_gelis_bul(int n, const int gelis_zamani[], const int bitti[]) {
    int min_gelis = -1;

    for(int i = 0; i < n; i++) {
        if (bitti[i] == 0) {
            if (min_gelis == -1 || gelis_zamani[i] < min_gelis) {
                min_gelis = gelis_zamani[i];
            }
        }
    }
    return min_gelis;
}

/*
 * Görev: FCFS (First Come First Served) algoritmasını çalıştırır.
 *        Orijinal dizileri bozmamak için indeks dizisi (sira) sıralanır.
 */
void fcfs_calistir(int n, const int gelis_zamani[], const int cpu_suresi[], int bitis_zamani[]) {
    int sira[MAX_SUREC], index, basla;
    sistemi_sifirla(n, bitis_zamani);
    printf("\n============ FCFS ============\n");

    for (int i = 0; i < n; i++) {
        sira[i] = i;
    }

    for (int i = 0; i < n - 1; i++) { // Bubble Sort Algoritması
        for (int j = 0; j < n - 1 - i; j++) {
            int a = sira[j];
            int b = sira[j+1];
            if (gelis_zamani[a] > gelis_zamani[b] || (gelis_zamani[a] == gelis_zamani[b] && a > b)) {
                sira[j] = b;
                sira[j+1] = a;
            }
        }
    }

    for (int i = 0; i < n; i++) { // Gantt şeması yazıcısı
        index = sira[i];
        if (g_saat < gelis_zamani[index]) {
            gantt_yaz(-1, g_saat, gelis_zamani[index]);
            g_saat = gelis_zamani[index];
        }
        basla = g_saat;
        g_saat += cpu_suresi[index];
        bitis_zamani[index] = g_saat;
        gantt_yaz(index + 1, basla, g_saat);
    }

    gantt_yaz(0, 0, 0);
}

/*
 * Görev: Kesintisiz SJF (Shortest Job First) algoritmasını çalıştırır.
 */
void sjf_calistir(int n, const int gelis_zamani[], const int cpu_suresi[], int bitis_zamani[]) {
    int bitti[MAX_SUREC] = {0};
    int tamamlanan = 0;
    int secilen, basla, sonraki;

    sistemi_sifirla(n, bitis_zamani);
    printf("\n============ SJF ============\n");

    while (tamamlanan < n) {

        secilen = -1;

        for (int i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis_zamani[i] <= g_saat) {
                if ((secilen == -1 || cpu_suresi[i] < cpu_suresi[secilen]) ||
                 (cpu_suresi[i] == cpu_suresi[secilen] && gelis_zamani[i] < gelis_zamani[secilen])) {
                    secilen = i;
                }
            }
        }

        if (secilen == -1) {
            sonraki = en_erken_gelis_bul(n, gelis_zamani, bitti);
            gantt_yaz(-1, g_saat, sonraki);
            g_saat = sonraki;
        } else {
            basla = g_saat;
            g_saat += cpu_suresi[secilen];
            bitis_zamani[secilen] = g_saat;
            bitti[secilen] = 1;
            gantt_yaz(secilen + 1, basla, g_saat);
            tamamlanan++;
        }
    }

    gantt_yaz(0, 0, 0);
}

/*
 * Görev: Tur tabanlı Round Robin algoritmasını çalıştırır.
 */
void rr_calistir(int n, const int gelis_zamani[], const int cpu_suresi[], int quantum, int bitis_zamani[]) {

    int kalan[MAX_SUREC];
    int bitti[MAX_SUREC] = {0};
    int tamamlanan = 0;
    int basla, sonraki, turda_calisti, calisma;

    sistemi_sifirla(n, bitis_zamani);
    printf("\n============ RR ============\n");

    for (int i = 0; i < n; i++) {
        kalan[i] = cpu_suresi[i];
    }

    while (tamamlanan < n)
    {
        turda_calisti = 0;

        for (int i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis_zamani[i] <= g_saat) {
                calisma = (kalan[i] < quantum) ? kalan[i] : quantum;
                basla = g_saat;
                g_saat += calisma;
                kalan[i] -= calisma;
                gantt_yaz(i + 1, basla, g_saat);
                turda_calisti = 1;
                
                if (kalan[i] == 0) {
                    bitis_zamani[i] = g_saat;
                    bitti[i] = 1;
                    tamamlanan++;
                }
            }
        }

        if (turda_calisti == 0 && tamamlanan < n) {
            sonraki = en_erken_gelis_bul(n, gelis_zamani, bitti);
            gantt_yaz(-1, g_saat, sonraki);
            g_saat = sonraki;
        }
    }
    
    gantt_yaz(0, 0, 0);
}

/*
 * Ortalama bekleme ve ortalama dönüş sürelerini hesaplar ve sonuçları pointer parametreler üzerinden döndürür.
 */
void ortalamalar(int n, const int gelis_zamani[], const int cpu_suresi[], const int bitis_zamani[],
                 double *ort_bekleme, double *ort_donus) {
    double top_bekleme = 0.0;
    double top_donus = 0.0;
    int donus, bekleme;

    for (int i = 0; i < n; i++) {
        donus = bitis_zamani[i] - gelis_zamani[i];
        bekleme = donus - cpu_suresi[i];
        top_donus += donus;
        top_bekleme += bekleme;
    }

    *ort_bekleme = top_bekleme / n;
    *ort_donus = top_donus / n;
}

/*
 * Süreç sonuç tablosunu ve algoritma özetini ekrana yazdırır, ortalama bekleme süresini return eder.
 */
double sonuc_yazdir(int n, const int gelis_zamani[], const int cpu_suresi[], const int bitis_zamani[]) {

    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t[%d]\t[%d]\t[%d]\t[%d]\t[%d]\n", i + 1, gelis_zamani[i], cpu_suresi[i], bitis_zamani[i], 
         bitis_zamani[i] - gelis_zamani[i], bitis_zamani[i] - gelis_zamani[i] - cpu_suresi[i]);
    }

    double ort_bek, ort_don;
    ortalamalar(n, gelis_zamani, cpu_suresi, bitis_zamani, &ort_bek, &ort_don);

    printf("Ortalama Bekleme Suresi : %.2f\n", ort_bek);
    printf("Ortalama Donus Suresi : %.2f\n", ort_don);
    printf("Baglam Degisimi Sayisi : %d\n", g_baglam_degisimi);

    return ort_bek;
}

/*
 *   Üç algoritmanın ortalama bekleme sürelerini karşılaştırır.
 *   Eşitlikte FCFS, SJF, Round Robin sırasıyla ilk olanı seçer.
 */
void karsilastir(double fcfs_bek, double sjf_bek, double rr_bek) {
    printf("\n=========== ALGORITMA KARSILASTIRMASI ===========\n");
    printf("---- FCFS: %.2f | SJF: %.2f | RR: %.2f ----\n", fcfs_bek, sjf_bek, rr_bek);

    if (fcfs_bek <= sjf_bek && fcfs_bek <= rr_bek) {
        printf("En iyi sonuc: FCFS | %.2f\n", fcfs_bek);
    }
    else if (sjf_bek < fcfs_bek && sjf_bek <= rr_bek) {
        printf("En iyi sonuc: SJF | %.2f\n", sjf_bek);
    } else {
        printf("En iyi sonuc: RR | %.2f\n", rr_bek);
    }
}