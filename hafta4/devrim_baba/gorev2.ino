void setup() {
  DDRB |= (1 << DDB1);
  
  TCCR1A = (1 << COM1A1) | (1 << WGM10);
  TCCR1B = (1 << WGM12) | (1 << CS11);

  OCR1A = 0;
}

void loop() {
  for ( int parlaklik = 0 ; parlaklik <= 255; parlaklik++){
      OCR1A = parlaklik;
      delay(10);
  }
  for (int parlaklik = 255; parlaklik >=0 ; parlaklik--){
      OCR1A = parlaklik;
      delay(10);
  }
}
