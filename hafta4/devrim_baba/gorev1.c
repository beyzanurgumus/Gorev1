#include <stdio.h>
#include <stdint.h>

int main() {
    uint32_t  n = 13;
    int sayac = 0;

    for (int i = 0 ; i < 32 ; i++) {
	if (n & 1) {
	    sayac++;
	}

	n = n >>1;
    }

    printf("1 bitlerinin sayisi: %d\n", sayac);

    return 0;
}
