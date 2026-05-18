#include "lcd.h"


void LCD_latch(void) {
    LCD_CTRL_PORT |= (1 << EN);
    _delay_us(1);
    LCD_CTRL_PORT &= ~(1 << EN);
    _delay_us(100);
}

void LCD_command(unsigned char cmd) {
    // Send high nibble
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | (cmd & 0xF0);
    LCD_CTRL_PORT &= ~(1 << RS);
    LCD_CTRL_PORT &= ~(1 << RW);
    LCD_latch();
    
    // Send low nibble
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | ((cmd << 4) & 0xF0);
    LCD_latch();
    
    _delay_ms(2);
}

void LCD_char(unsigned char data) {
    // Send high nibble
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | (data & 0xF0);
    LCD_CTRL_PORT |= (1 << RS);
    LCD_CTRL_PORT &= ~(1 << RW);
    LCD_latch();
    
    // Send low nibble
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | ((data << 4) & 0xF0);
    LCD_latch();
    
    _delay_ms(2);
}

void LCD_init(void) {
    LCD_DDR = 0xFF; // All PORTC as output
    _delay_ms(20);
    
    // Initial sequence for 4-bit mode
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | 0x30;
    LCD_latch();
    _delay_ms(5);
    LCD_latch();
    _delay_us(200);
    LCD_latch();
    
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | 0x20; // 4-bit mode
    LCD_latch();
    
    LCD_command(0x28); // 2 line, 5x7 matrix
    LCD_command(0x0C); // Display on, cursor off
    LCD_command(0x06); // Increment cursor
    LCD_command(0x01); // Clear display
    _delay_ms(2);
}

void LCD_string(const char* str) {
    while (*str) {
        LCD_char(*str++);
    }
}

void LCD_clear(void) {
    LCD_command(0x01);
}

void LCD_set_cursor(unsigned char row, unsigned char col) {
    unsigned char pos[] = {0x80, 0xC0};
    LCD_command(pos[row] + col);
}

