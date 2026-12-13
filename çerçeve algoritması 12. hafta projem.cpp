#include <stdio.h>

#define N 12

int cerceveler[4];
int sayac[4];
int sonuc[8];

int diziA[N] = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
int diziB[N] = {1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4};

int simuleEt(int dizi[], int uzunluk, int cerceveSayisi, int algoritma)
{
    int i, j, sayfa, bulundu, bosYer, kurban;
    int hataSayisi = 0, isabetSayisi = 0;
    int siradaki = 0;
    int saat = 0;

    for (j = 0; j < cerceveSayisi; j++) {
        cerceveler[j] = -1;
        sayac[j] = 0;
    }

    printf("\n--- %s, %d cerceve ---\n", algoritma == 0 ? "FIFO" : "LRU", cerceveSayisi);
    printf("Sayfa | Cerceveler | Durum\n");

    for (i = 0; i < uzunluk; i++) {
        sayfa = dizi[i];
        saat++;

        bulundu = -1;
        for (j = 0; j < cerceveSayisi; j++) {
            if (cerceveler[j] == sayfa) bulundu = j;
        }

        if (bulundu != -1) {
            isabetSayisi++;
            sayac[bulundu] = saat;
        } else {
            hataSayisi++;

            bosYer = -1;
            for (j = 0; j < cerceveSayisi; j++) {
                if (cerceveler[j] == -1) {
                    bosYer = j;
                    break;
                }
            }

            if (bosYer != -1) {
                kurban = bosYer;
            } else if (algoritma == 0) {
                kurban = siradaki;
                siradaki = (siradaki + 1) % cerceveSayisi;
            } else {
                kurban = 0;
                for (j = 1; j < cerceveSayisi; j++) {
                    if (sayac[j] < sayac[kurban]) kurban = j;
                }
            }
            cerceveler[kurban] = sayfa;
            sayac[kurban] = saat;
        }

        printf("  %2d  |", sayfa);
        for (j = 0; j < cerceveSayisi; j++) {
            if (cerceveler[j] == -1) printf("  -");
            else printf(" %2d", cerceveler[j]);
        }
        printf("  | %s\n", bulundu != -1 ? "ISABET" : "HATA");
    }

    printf("\n%-24s: %d\n", "Toplam Referans", uzunluk);
    printf("%-24s: %d\n", "Toplam Sayfa Hatasi", hataSayisi);
    printf("%-24s: %d\n", "Toplam Isabet", isabetSayisi);
    printf("%-24s: %.2f %%\n", "Sayfa Hatasi Orani", hataSayisi * 100.0 / uzunluk);

    return hataSayisi;
}

int main(void)
{
    int s, a, cs;

    for (s = 0; s < 2; s++) {
        printf("\n==== SENARYO %c ====\n", s == 0 ? 'A' : 'B');
        for (a = 0; a < 2; a++) {
            for (cs = 3; cs <= 4; cs++) {
                if (s == 0)
                    sonuc[s * 4 + a * 2 + (cs - 3)] = simuleEt(diziA, N, cs, a);
                else
                    sonuc[s * 4 + a * 2 + (cs - 3)] = simuleEt(diziB, N, cs, a);
            }
        }
    }

    printf("\n==== OZET (sayfa hatasi sayisi) ====\n");
    printf("%-10s | %-8s | %-8s\n", "", "3 cerceve", "4 cerceve");
    printf("A - FIFO   | %-9d | %-9d\n", sonuc[0], sonuc[1]);
    printf("A - LRU    | %-9d | %-9d\n", sonuc[2], sonuc[3]);
    printf("B - FIFO   | %-9d | %-9d\n", sonuc[4], sonuc[5]);
    printf("B - LRU    | %-9d | %-9d\n", sonuc[6], sonuc[7]);

    return 0;
}
