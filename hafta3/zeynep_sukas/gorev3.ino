void setup() {
    DDRD &= ~(1 << PD2);
    PORTD |= (1 << PD2);

    DDRB |= (1 << PB0);
}

void loop() {
    if (!(PIND & (1 << PD2))) {
        delay(20);

        if (!(PIND & (1 << PD2))) {
            PORTB ^= (1 << PB0);

            while (!(PIND & (1 << PD2))) {
            }

            delay(20);
        }
    }
}
