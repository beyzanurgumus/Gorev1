#include <avr/io.h>
#include <util/delay.h>

void setup() {
    DDRB |= (1 << 0);
    DDRD &= ~(1 << 2);
    PORTD |= (1 << 2);
}

void loop() {

    if ((PIND & (1 << 2)) == 0) {
        _delay_ms(20); // debounce icin 20 ms bekle


        if ((PIND & (1 << 2)) == 0) {
            PORTB ^= (1 << 0);

            // buton bırakılana kadar bekle
            while ((PIND & (1 << 2)) == 0) {
            }
            _delay_ms(20);
        }
    }
}
