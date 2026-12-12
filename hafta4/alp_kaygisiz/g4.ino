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

  ADMUX = (1 << REFS0);
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

  sei();
}

void loop() {
  if (estop) {
    OCR1A = 0;
    Serial.println("E-STOP");
    while (1);
  }

  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));

  uint16_t val = ADC;
  OCR1A = val >> 2;

  Serial.println(val);
  delay(50);
}