#include <avr/io.h>
#include <avr/interrupt.h>

volatile bool eStopFlag = false;

ISR(INT0_vect) {
  eStopFlag = true;
}

void setup() {
  Serial.begin(115200);

  DDRB  |= (1 << PB1);
  DDRD  &= ~(1 << PD2);
  PORTD |= (1 << PD2);

  TCCR1A = (1 << COM1A1) | (1 << WGM10);
  TCCR1B = (1 << WGM12) | (1 << CS11);
  OCR1A  = 0;

  EICRA |= (1 << ISC01);
  EICRA &= ~(1 << ISC00);

  EIMSK |= (1 << INT0);
  sei();
}

void loop() {
  if (eStopFlag) {
    OCR1A = 0;
TCCR1A &= ~(1 << COM1A1);    Serial.println("E-STOP");
    while (true) {
    }
  }

  for (int duty = 0; duty <= 255; duty++) {
    if (eStopFlag) break;
    OCR1A = duty;
    delay(4);
  }

  for (int duty = 254; duty >= 0; duty--) {
    if (eStopFlag) break;
    OCR1A = duty;
    delay(4);
  }
}

