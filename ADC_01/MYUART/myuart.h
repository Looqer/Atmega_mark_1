/*
 * myuart.h
 *
 *  Created on: 17 kwi 2024
 *      Author: Looqer
 */

#ifndef MYUART_MYUART_H_
#define MYUART_MYUART_H_

#define UART_BAUD 19200
#define __UBRR ((F_CPU+UART_BAUD*8UL) / (16UL*UART_BAUD)-1)

void uart_init( uint16_t _UBRR);
void uart_putc(  char data );

#endif /* MYUART_MYUART_H_ */
