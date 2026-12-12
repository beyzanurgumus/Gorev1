void setup() {
  DDRB |= (1 << PB1);
  TCCR1A = (1 << COM1A1) | (1 << WGM10);
  TCCR1B = (1 << WGM12) | (1 << CS11);
}

void loop() {
  int i;
  for (i = 0; i <= 255; i++) {
    OCR1A = i;
    delay(2);
  }

  for (i = 255; i >= 0; i--) {
    OCR1A = i;
    delay(2);
  }
}

