#ifndef UART_H
#define UART_H

#include <avr/io.h>
#include <stdio.h>

#define BAUD 9600
#define MYUBRR (F_CPU/16/BAUD-1)

void UART_init(unsigned int ubrr);
void UART_send(unsigned char data);
unsigned char UART_receive(void);
void UART_print(const char* str);

#endif
