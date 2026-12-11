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
  DDRC  &= ~(1 << PC0);
  DIDR0 |= (1 << ADC0D); 

  TCCR1A = (1 << COM1A1) | (1 << WGM10);
  TCCR1B = (1 << WGM12) | (1 << CS11);
  OCR1A  = 0;

  ADMUX  = (1 << REFS0);
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));

  EICRA |= (1 << ISC01);
  EICRA &= ~(1 << ISC00);
  EIMSK |= (1 << INT0);
  sei();
}

void loop() {
  if (eStopFlag) {
    OCR1A = 0;
    TCCR1A &= ~(1 << COM1A1);
    Serial.println("E-STOP");
    while (true);
  }

  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));

  uint8_t low  = ADCL;
  uint8_t high = ADCH;
  uint16_t adcVal = (high << 8) | low;

  uint8_t pwmVal = adcVal / 4;

  if (pwmVal == 0) {
    TCCR1A &= ~(1 << COM1A1); 
  } else {
    TCCR1A |= (1 << COM1A1);
    OCR1A = pwmVal;
  }

  Serial.print("ADC: ");
  Serial.print(adcVal);
  Serial.print(" | PWM: ");
  Serial.println(pwmVal);

  delay(50);
}

