#include <stdio.h>

int hammingWeight(int n) {

    int sayac = 0;
    while (n > 0) {
        if ((n&1)) {
            sayac++;
        } n>>= 1;
    } 
    return sayac;
}
int main() {
    printf("Sonuc: %d\n", hammingWeight(11));
    printf("Sonuc: %d\n", hammingWeight(128));
    return 0;
}
