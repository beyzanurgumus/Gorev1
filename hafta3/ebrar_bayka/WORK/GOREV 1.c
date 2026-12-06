#include <stdio.h>

int main() {
   
    int mesafeler[10] = {15, 300, 1, 450, 42, 80, 25, 60, 50, 35};
    
    int min_mesafe = 401; 
    int max_mesafe = 1;   
    int toplam = 0;
    int gecerli_sayac = 0;

    for (int i = 0; i < 10; i++) {
        if (mesafeler[i] >= 2 && mesafeler[i] <= 400) {
            if (mesafeler[i] < min_mesafe) {
                min_mesafe = mesafeler[i];
            }
            if (mesafeler[i] > max_mesafe) {
                max_mesafe = mesafeler[i];
            }
            toplam += mesafeler[i];
            gecerli_sayac++;
        }
    }

    if (gecerli_sayac > 0) {
        double ortalama = (double)toplam / gecerli_sayac;
        printf("Minimum gecerli mesafe: %d cm\n", min_mesafe);
        printf("Maksimum gecerli mesafe: %d cm\n", max_mesafe);
        printf("Gecerli olcumlerin ortalamasi: %.2f cm\n", ortalama);
    } else {
        printf("Gecerli olcum bulunamadi.\n");
    }

    return 0;
}
