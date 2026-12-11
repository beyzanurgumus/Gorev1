#include <Arduino.h>
#include <avr/interrupt.h>
#include <stdint.h>

volatile bool acil_durdur = false;

ISR(INT0_vect) {
    acil_durdur = true;
}

void setup() {
    Serial.begin(9600);
    ADMUX = (1 << REFS0); // Referans gerilimi 5V yi seçer
    
    ADCSRA = (1 << ADEN);  // ADC yi açar
             // S2 S1 S0 Prescaler ayarının bir parçasıdır
             (1 << ADPS2); 
             (1 << ADPS1);
             (1 << ADPS0);
    // D9 çıkış
    DDRB |= (1 << DDB1);

    // D2 giriş 
    DDRD &= ~(1 << DDD2);
    PORTD |= (1 << PORTD2);

    // INT0 düşen kenar
    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);

    // INT0 kesmesini etkinleştirir
    EIMSK |= (1 << INT0);

    // Global kesmeleri açar
    sei();

    // Timer1 Fast PWM
    TCCR1A = (1 << COM1A1) | (1 << WGM10);
    TCCR1B = (1 << WGM12) | (1 << CS11);

    OCR1A = 0;
}

void loop() {
    if (acil_durdur) {
        TCCR1A &= ~(1 << COM1A1);
        PORTB &= ~(1 << PORTB1);

        Serial.println("E-STOP");

        while (1) {
        }
    }

    ADCSRA |= (1 << ADSC);

    while ( ADCSRA & (1 << ADSC)){

    }

    uint16_t adc_deger = ADC;
    uint8_t pwm_deger = adc_deger / 4;
    OCR1A = pwm_deger;

    Serial.println(adc_deger);
    delay(10);
}
