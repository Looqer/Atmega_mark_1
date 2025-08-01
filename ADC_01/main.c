#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>

#include "MYUART/myuart.h"

#define LED      (1<<PD7)
#define BUZZER   (1<<PD6)

#define LED_ON    PORTD |= LED
#define LED_OFF   PORTD &= ~LED

#define BUZZER_ON  PORTD |= BUZZER
#define BUZZER_OFF PORTD &= ~BUZZER

// Inicjalizacja ADC
void adc_init() {
    ADMUX = (1 << REFS0); // Vcc jako napiêcie odniesienia, kana³ 0 (PC0)
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // W³¹cz ADC, preskaler 64
}

// Odczyt z kana³u ADC0
uint16_t adc_read() {
    ADMUX = (ADMUX & 0xF0) | 0; // Kana³ 0 (PC0 = pin 23)
    ADCSRA |= (1 << ADSC); // Start konwersji
    while (ADCSRA & (1 << ADSC)); // Czekaj na zakoñczenie
    return ADC; // Zwróæ wynik
}

// OpóŸnienie z mo¿liwoœci¹ zmiennej wartoœci
void delay_ms_var(uint16_t ms) {
    for (uint16_t i = 0; i < ms; i++) {
        _delay_ms(1);
    }
}

// Generowanie tonu 2kHz na buzzerze przez podan¹ liczbê ms
void buzzer_2kHz(uint16_t duration_ms) {
    // Pó³okres = 250us (0.25ms), wiêc na 1ms mamy 2 cykle
    uint32_t cycles = (uint32_t)duration_ms * 2;

    for(uint32_t i = 0; i < cycles; i++) {
        BUZZER_ON;
        _delay_us(250);
        BUZZER_OFF;
        _delay_us(250);
    }
}

int main(void) {
    DDRD |= LED | BUZZER;  // PD7 i PD6 jako wyjœcia
    uart_init(__UBRR);
    adc_init();

    uint16_t adc_val = 0;
    uint16_t delay = 0;

    while(1) {
        adc_val = adc_read(); // Odczyt ADC 0–1023
        delay = 50 + ((uint32_t)adc_val * 950) / 1023; // Skalowanie 50–1000 ms

        LED_ON;
        buzzer_2kHz(delay);   // Generuj ton 2kHz podczas gdy dioda œwieci

        LED_OFF;
        delay_ms_var(delay);  // Przerwa bez diody i buzzera
    }
}
