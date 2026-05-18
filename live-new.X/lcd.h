#ifndef LCD_H
#define LCD_H

#ifndef F_CPU
#define F_CPU 11059200UL
#endif

#include <avr/io.h>
#include <util/delay.h>

#define LCD_DATA_PORT PORTC
#define LCD_CTRL_PORT PORTC
#define LCD_DDR DDRC

#define EN PC0
#define RW PC1
#define RS PC2

void LCD_init(void);
void LCD_command(unsigned char cmd);
void LCD_char(unsigned char data);
void LCD_string(const char* str);
void LCD_clear(void);
void LCD_set_cursor(unsigned char row, unsigned char col);

#endif
