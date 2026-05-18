#include "adc.h"

void ADC_init(void) {
    // AVCC with external capacitor at AREF pin
    // Left Adjust Result (ADLAR = 1) to read ADCH for 8-bit resolution
    ADMUX = (1 << REFS0) | (1 << ADLAR);
    // ADC Enable and prescaler of 64 (11.0592MHz / 64 = 172.8kHz)
    // 13.5 cycles per conversion = 78us (fits in 125us window)
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);
}

uint8_t ADC_read(uint8_t ch) {
    // Select channel (0-7)
    ADMUX = (ADMUX & 0xF0) | (ch & 0x0F);
    // Start conversion
    ADCSRA |= (1 << ADSC);
    // Wait for conversion to complete
    while (ADCSRA & (1 << ADSC));
    // Return high byte (8-bit resolution)
    return ADCH;
}
