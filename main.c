#include <stdio.h>

#define MAX_SUREC 50
#define MAX_BLOK 500


void sistemi_sifirla(int n, int cpu[], int kalan[], int bitis[],
                     int gantt_tip[], int gantt_no[], int gantt_bas[], int gantt_bit[],
                     int *gantt_sayi, int *baglam_degisimi, int *son_calisan_no) {
    int i;
    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
        bitis[i] = 0;
    }
    *gantt_sayi = 0;
    *baglam_degisimi = 0;
    *son_calisan_no = -1;
}


void blok_ekle(int gantt_tip[], int gantt_no[], int gantt_bas[], int gantt_bit[],
               int *gantt_sayi, int tip, int no, int bas, int bit,
               int *baglam_degisimi, int *son_calisan_no) {
    int idx = *gantt_sayi;
    if (idx >= MAX_BLOK) {
        return;
    }

    gantt_tip[idx] = tip;
    gantt_no[idx] = no;
    gantt_bas[idx] = bas;
    gantt_bit[idx] = bit;
    *gantt_sayi = idx + 1;

    
    if (tip == 1) {
        if (*son_calisan_no != -1 && *son_calisan_no != no) {
            *baglam_degisimi = *baglam_degisimi + 1;
        }
        *son_calisan_no = no;
    }
}


int sonraki_gelis_bul(int n, int gelis[], int kalan[]) {
    int i, en_erken = -1;
    for (i = 0; i < n; i++) {
        if (kalan[i] > 0) {
            if (en_erken == -1 || gelis[i] < en_erken) {
                en_erken = gelis[i];
            }
        }
    }
    return en_erken;
}


void fcfs(int n, int no[], int gelis[], int cpu[], int kalan[], int bitis[],
          int gantt_tip[], int gantt_no[], int gantt_bas[], int gantt_bit[],
          int *gantt_sayi, int *baglam_degisimi, int *son_calisan_no) {
    int bitti = 0, saat = 0;

    while (bitti < n) {
        int sec = -1, i;

        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                if (sec == -1 || gelis[i] < gelis[sec] ||
                    (gelis[i] == gelis[sec] && no[i] < no[sec])) {
                    sec = i;
                }
            }
        }

        if (sec == -1) {
            int gel = sonraki_gelis_bul(n, gelis, kalan);
            if (gel > saat) {
                blok_ekle(gantt_tip, gantt_no, gantt_bas, gantt_bit,
                          gantt_sayi, 0, -1, saat, gel, baglam_degisimi, son_calisan_no);
                saat = gel;
            }
        } else {
            int bas = saat;
            saat += kalan[sec];
            kalan[sec] = 0;
            bitis[sec] = saat;
            bitti++;

            blok_ekle(gantt_tip, gantt_no, gantt_bas, gantt_bit,
                      gantt_sayi, 1, no[sec], bas, saat, baglam_degisimi, son_calisan_no);
        }
    }
}


void sjf(int n, int no[], int gelis[], int cpu[], int kalan[], int bitis[],
         int gantt_tip[], int gantt_no[], int gantt_bas[], int gantt_bit[],
         int *gantt_sayi, int *baglam_degisimi, int *son_calisan_no) {
    int bitti = 0, saat = 0;

    while (bitti < n) {
        int sec = -1, i;

        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                if (sec == -1 ||
                    cpu[i] < cpu[sec] ||
                    (cpu[i] == cpu[sec] && gelis[i] < gelis[sec]) ||
                    (cpu[i] == cpu[sec] && gelis[i] == gelis[sec] && no[i] < no[sec])) {
                    sec = i;
                }
            }
        }

        if (sec == -1) {
            int gel = sonraki_gelis_bul(n, gelis, kalan);
            if (gel > saat) {
                blok_ekle(gantt_tip, gantt_no, gantt_bas, gantt_bit,
                          gantt_sayi, 0, -1, saat, gel, baglam_degisimi, son_calisan_no);
                saat = gel;
            }
        } else {
            int bas = saat;
            saat += kalan[sec];
            kalan[sec] = 0;
            bitis[sec] = saat;
            bitti++;

            blok_ekle(gantt_tip, gantt_no, gantt_bas, gantt_bit,
                      gantt_sayi, 1, no[sec], bas, saat, baglam_degisimi, son_calisan_no);
        }
    }
}


void round_robin(int n, int no[], int gelis[], int cpu[], int kalan[], int bitis[],
                 int quantum, int gantt_tip[], int gantt_no[], int gantt_bas[],
                 int gantt_bit[], int *gantt_sayi, int *baglam_degisimi,
                 int *son_calisan_no) {
    int bitti = 0, saat = 0;

    while (bitti < n) {
        int calisti = 0, i;

        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                int sure = kalan[i] < quantum ? kalan[i] : quantum;
                int bas = saat;

                saat += sure;
                kalan[i] -= sure;
                calisti = 1;

                blok_ekle(gantt_tip, gantt_no, gantt_bas, gantt_bit,
                          gantt_sayi, 1, no[i], bas, saat, baglam_degisimi, son_calisan_no);

                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    bitti++;
                }
            }
        }

        if (!calisti) {
            int gel = sonraki_gelis_bul(n, gelis, kalan);
            if (gel > saat) {
                blok_ekle(gantt_tip, gantt_no, gantt_bas, gantt_bit,
                          gantt_sayi, 0, -1, saat, gel, baglam_degisimi, son_calisan_no);
                saat = gel;
            }
        }
    }
}


void gantt_yazdir(int gantt_tip[], int gantt_no[], int gantt_bas[],
                  int gantt_bit[], int gantt_sayi) {
    int i;
    printf("Gantt Semasi:\n");
    for (i = 0; i < gantt_sayi; i++) {
        if (gantt_tip[i] == 1) {
            printf("[P%d %d-%d]", gantt_no[i], gantt_bas[i], gantt_bit[i]);
        } else {
            printf("[BOS %d-%d]", gantt_bas[i], gantt_bit[i]);
        }

        if ((i + 1) % 6 == 0 || i == gantt_sayi - 1) {
            printf("\n");
        } else {
            printf(" ");
        }
    }
}


void tablo_ve_ozet(int n, int no[], int gelis[], int cpu[], int bitis[],
                   int baglam_degisimi, double *ort_bekleme, double *ort_donus) {
    int i;
    double top_bek = 0.0, top_don = 0.0;

    printf("\nSurec | Gelis | CPU | Bitis | Donus | Bekleme\n");
    for (i = 0; i < n; i++) {
        int donus = bitis[i] - gelis[i];
        int bekleme = donus - cpu[i];
        top_don += donus;
        top_bek += bekleme;

        printf("P%-4d | %-5d | %-3d | %-5d | %-5d | %-7d\n",
               no[i], gelis[i], cpu[i], bitis[i], donus, bekleme);
    }

    *ort_bekleme = top_bek / n;
    *ort_donus = top_don / n;

    printf("\nOrtalama Bekleme Suresi: %.2f\n", *ort_bekleme);
    printf("Ortalama Donus Suresi: %.2f\n", *ort_donus);
    printf("Baglam Degisimi: %d\n\n", baglam_degisimi);
}


void karsilastir(double fcfs_bek, double sjf_bek, double rr_bek) {
    printf("=== KARSILASTIRMA ===\n");
    printf("FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n", fcfs_bek, sjf_bek, rr_bek);

    if (fcfs_bek <= sjf_bek && fcfs_bek <= rr_bek) {
        printf("En iyi (en dusuk bekleme): FCFS (%.2f)\n", fcfs_bek);
    } else if (sjf_bek < fcfs_bek && sjf_bek <= rr_bek) {
        printf("En iyi (en dusuk bekleme): SJF (%.2f)\n", sjf_bek);
    } else {
        printf("En iyi (en dusuk bekleme): Round Robin (%.2f)\n", rr_bek);
    }
}


int main(void) {
    int n, quantum, i;
    int no[MAX_SUREC], gelis[MAX_SUREC], cpu[MAX_SUREC], kalan[MAX_SUREC], bitis[MAX_SUREC];
    int gantt_tip[MAX_BLOK], gantt_no[MAX_BLOK], gantt_bas[MAX_BLOK], gantt_bit[MAX_BLOK];
    int gantt_sayi = 0, baglam_degisimi = 0, son_calisan_no = -1;
    double fcfs_bek = 0.0, fcfs_don = 0.0;
    double sjf_bek = 0.0, sjf_don = 0.0;
    double rr_bek = 0.0, rr_don = 0.0;

    printf("Surec sayisi: ");
    scanf("%d", &n);
    if (n <= 0 || n > MAX_SUREC) {
        printf("Gecersiz surec sayisi.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        no[i] = i + 1;
        printf("P%d (gelis cpu): ", no[i]);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("Quantum: ");
    scanf("%d", &quantum);

    
    sistemi_sifirla(n, cpu, kalan, bitis, gantt_tip, gantt_no, gantt_bas, gantt_bit,
                    &gantt_sayi, &baglam_degisimi, &son_calisan_no);
    fcfs(n, no, gelis, cpu, kalan, bitis, gantt_tip, gantt_no, gantt_bas, gantt_bit,
         &gantt_sayi, &baglam_degisimi, &son_calisan_no);
    printf("\n--- FCFS ---\n");
    gantt_yazdir(gantt_tip, gantt_no, gantt_bas, gantt_bit, gantt_sayi);
    tablo_ve_ozet(n, no, gelis, cpu, bitis, baglam_degisimi, &fcfs_bek, &fcfs_don);

    
    sistemi_sifirla(n, cpu, kalan, bitis, gantt_tip, gantt_no, gantt_bas, gantt_bit,
                    &gantt_sayi, &baglam_degisimi, &son_calisan_no);
    sjf(n, no, gelis, cpu, kalan, bitis, gantt_tip, gantt_no, gantt_bas, gantt_bit,
        &gantt_sayi, &baglam_degisimi, &son_calisan_no);
    printf("\n--- SJF ---\n");
    gantt_yazdir(gantt_tip, gantt_no, gantt_bas, gantt_bit, gantt_sayi);
    tablo_ve_ozet(n, no, gelis, cpu, bitis, baglam_degisimi, &sjf_bek, &sjf_don);

    
    sistemi_sifirla(n, cpu, kalan, bitis, gantt_tip, gantt_no, gantt_bas, gantt_bit,
                    &gantt_sayi, &baglam_degisimi, &son_calisan_no);
    round_robin(n, no, gelis, cpu, kalan, bitis, quantum, gantt_tip, gantt_no,
                gantt_bas, gantt_bit, &gantt_sayi, &baglam_degisimi, &son_calisan_no);
    printf("\n--- ROUND ROBIN ---\n");
    gantt_yazdir(gantt_tip, gantt_no, gantt_bas, gantt_bit, gantt_sayi);
    tablo_ve_ozet(n, no, gelis, cpu, bitis, baglam_degisimi, &rr_bek, &rr_don);

    karsilastir(fcfs_bek, sjf_bek, rr_bek);

    return 0;
}
