volatile uint8_t stop = 0;

ISR(INT0_vect) {
  stop = 1;
}

void setup() {
  Serial.begin(9600);

  DDRB |= (1 << PB1);
  TCCR1A = (1 << COM1A1) | (1 << WGM10);
  TCCR1B = (1 << WGM12) | (1 << CS11);

  DDRD &= ~(1 << PD2);
  PORTD |= (1 << PD2);
  EICRA = (1 << ISC01);
  EIMSK = (1 << INT0);
  sei();

  ADMUX = (1 << REFS0);
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

void loop() {
  if (stop) {
    OCR1A = 0;
    TCCR1A = 0;
    PORTB &= ~(1 << PB1);
    Serial.println("E-STOP");
    while (1);
  }

  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));

  int deger = ADC;
  OCR1A = deger / 4;

  Serial.println(deger);
  delay(50);
}

