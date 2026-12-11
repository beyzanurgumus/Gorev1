#include <stdio.h>
#include <stdint.h>

int hammingWeight(uint32_t n) {
    int sayac = 0;
    while (n != 0) {
        sayac += (n & 1);
        n >>= 1;
    }
    return sayac;
}

int main() {
    printf("5   -> %d\n", hammingWeight(5));
    printf("6   -> %d\n", hammingWeight(6));
    printf("11  -> %d\n", hammingWeight(11));
    printf("128 -> %d\n", hammingWeight(128));
    printf("255 -> %d\n", hammingWeight(255));
    printf("0   -> %d\n", hammingWeight(0));
    return 0;
}
