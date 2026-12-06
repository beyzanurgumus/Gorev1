void setup() {
     DDRB = 0B00001111 ;
}

void loop() {
    for (int i = 0; i < 4; i++){
        PORTB = (1 << i);
        delay(250);
    }
}
