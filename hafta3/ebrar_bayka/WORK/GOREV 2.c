#include <stdio.h>
#include <stdint.h>

#define SET_BIT(REG, BIT)    ((REG) |= (1U << (BIT)))
#define CLR_BIT(REG, BIT)    ((REG) &= ~(1U << (BIT)))
#define TOGGLE_BIT(REG, BIT) ((REG) ^= (1U << (BIT)))
#define READ_BIT(REG, BIT)   (((REG) >> (BIT)) & 1U)

int main() {
    uint8_t deger = 5; 
    printf("Baslangic degeri: %u\n", deger);

    
    SET_BIT(deger, 1);
    printf("SET_BIT sonrasi: %u\n", deger);

   
    CLR_BIT(deger, 2);
    printf("CLR_BIT sonrasi: %u\n", deger);


    TOGGLE_BIT(deger, 0);
    printf("TOGGLE_BIT sonrasi: %u\n", deger);

    uint8_t bit_durumu = READ_BIT(deger, 1);
    printf("READ_BIT ciktisi: %u\n", bit_durumu);

    uint8_t max_deger = 255;
    max_deger = max_deger + 1;
    printf("uint8_t turunde 255 + 1 sonucu: %u\n", max_deger);

    return 0;
}
