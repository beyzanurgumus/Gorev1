#include <Arduino.h>
#include <avr/interrupt.h>

volatile bool acil_durdur = false;

ISR(INT0_vect) {
    acil_durdur = true;
}

void setup() {
    Serial.begin(9600);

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

    // LED parlaklığını arttırır
    for (int parlaklik = 0; parlaklik <= 255; parlaklik += 5) {
        if (acil_durdur) break;

        OCR1A = parlaklik;
        delay(100);
    }

    // LED parlaklığını azaltır
    for (int parlaklik = 255; parlaklik >= 0; parlaklik -= 5) {
        if (acil_durdur) break;

        OCR1A = parlaklik;
        delay(100);
    }
}
