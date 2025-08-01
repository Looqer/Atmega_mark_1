/*
 * myuart.c
 *
 *  Created on: 17 kwi 2024
 *      Author: Looqer
 */


#include "avr/io.h"

#include "myuart.h"

void uart_init( uint16_t _UBRR) {

	UBRRH = (uint8_t)(_UBRR>>8);
	UBRRL = (uint8_t)_UBRR;

	UCSRB = (1<<TXEN);
}

void uart_putc(  char data )
{
	/* Wait for empty transmit buffer */
	while ( !( UCSRA & (1<<UDRE)) );
	/* Put data into buffer, sends the data */
	UDR = data;
}
