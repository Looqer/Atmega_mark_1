/*
 * main.c
 *
 *  Created on: 16 kwi 2024
 *      Author: Looqer
 */

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <stdio.h>

#define POT_PIN 0  // Pin PC0 (ADC0) dla potencjometru

// Funkcja inicjalizuj¹ca UART
void uart_init(unsigned int ubrr) {
    UBRRH = (unsigned char)(ubrr>>8);
    UBRRL = (unsigned char)ubrr;
    UCSRB = (1<<TXEN);  // W³¹cz nadawanie
    UCSRC = (1<<UCSZ1) | (1<<UCSZ0);  // 8 bitów danych
}

// Funkcja do wysy³ania pojedynczego znaku przez UART
void uart_putc(char c) {
    while (!(UCSRA & (1<<UDRE)));  // Czekaj na pusty rejestr nadawania
    UDR = c;  // Wyœlij znak
}

// Funkcja do wysy³ania ci¹gu znaków przez UART
void uart_puts(char *s) {
    while (*s) {
        uart_putc(*s);
        s++;
    }
}

// Funkcja inicjalizuj¹ca ADC
void ADC_init() {
    ADMUX = (1 << REFS0);               // Vcc jako napiêcie odniesienia
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);  // W³¹czenie ADC, prescaler 64
}

// Funkcja odczytuj¹ca wartoœæ z ADC
uint16_t ADC_read(uint8_t channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);  // Wybór kana³u ADC
    ADCSRA |= (1 << ADSC);                     // Rozpoczêcie konwersji
    while (ADCSRA & (1 << ADSC));              // Czekaj na zakoñczenie konwersji
    return ADC;                               // Zwróæ wynik konwersji
}

int main(void) {
    uint16_t adc_value = 0;
    char buffer[10];  // Bufor do konwersji liczby na tekst

    // Inicjalizujemy UART
    uart_init(51);  // Ustawienie baud rate na 9600 przy F_CPU = 8 MHz

    // Inicjalizacja ADC
    ADC_init();

    while (1) {
        // Odczytujemy wartoœæ z potencjometru (0-1023)
        adc_value = ADC_read(POT_PIN);

        // Konwertujemy wartoœæ na ci¹g znaków
        sprintf(buffer, "ADC: %d\n", adc_value);

        // Wysy³amy wynik do konsoli
        uart_puts(buffer);

        _delay_ms(1000);  // Czekamy 1 sekundê przed kolejnym odczytem
    }

    return 0;
}
