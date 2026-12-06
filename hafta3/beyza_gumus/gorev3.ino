void setup() {
    DDRB |= 0b00001111;

}

void loop() {
    PORTB = 0b00001111;
    delay(300);
    PORTB = 0b00000000;
    delay(300);

    for (int i = 0; i < 4; i++) {
        PORTB = (1 << i);
        delay(300);
    }
}
