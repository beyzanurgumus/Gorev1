volatile bool estop = false;

ISR(INT0_vect) {
  estop = true;
}

void setup() {
  Serial.begin(9600);

  DDRB |= (1 << PB1);
  TCCR1A = (1 << COM1A1) | (1 << WGM10);
  TCCR1B = (1 << WGM12) | (1 << CS11);
  OCR1A = 0;

  DDRD &= ~(1 << PD2);
  PORTD |= (1 << PD2);

  EICRA = (1 << ISC01);
  EIMSK |= (1 << INT0);
  sei();
}

void loop() {
  for (int i = 0; i <= 255; i++) {
    if (estop) break;
    OCR1A = i;
    delay(5);
  }

  for (int i = 255; i >= 0; i--) {
    if (estop) break;
    OCR1A = i;
    delay(5);
  }

  if (estop) {
    OCR1A = 0;
    Serial.println("E-STOP");
    while (1);
  }
}