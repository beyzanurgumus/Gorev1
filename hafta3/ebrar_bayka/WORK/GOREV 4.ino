#define DEBOUNCE 20

void setup() {
  DDRB |= 0b00001111;     
  DDRD &= ~0b00111100;     
  PORTD |= 0b00111100;     
}

void loop() {
 
  if (!(PIND & (1 << PD2))) {
    delay(DEBOUNCE);
    if (!(PIND & (1 << PD2))) {
      PORTB ^= (1 << PB0);
      while (!(PIND & (1 << PD2))) {
      }
      delay(DEBOUNCE);
    }
  }

 
  if (!(PIND & (1 << PD3))) {
    delay(DEBOUNCE);
    if (!(PIND & (1 << PD3))) {
      PORTB ^= (1 << PB1);
      while (!(PIND & (1 << PD3))) {
      }
      delay(DEBOUNCE);
    }
  }

  
  if (!(PIND & (1 << PD4))) {
    delay(DEBOUNCE);
    if (!(PIND & (1 << PD4))) {
      PORTB ^= (1 << PB2);
      while (!(PIND & (1 << PD4))) {
      }
      delay(DEBOUNCE);
    }
  }

  
  if (!(PIND & (1 << PD5))) {
    delay(DEBOUNCE);
    if (!(PIND & (1 << PD5))) {
      PORTB ^= (1 << PB3);
      while (!(PIND & (1 << PD5))) {
      }
      delay(DEBOUNCE);
    }
  }
}
