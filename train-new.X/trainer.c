#define F_CPU 11059200UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdlib.h>
#include <string.h>

#include "uart.h"
#include "lcd.h"
#include "adc.h"
#include "timer.h"

#define FRAME_SIZE 128
#define TOTAL_FRAMES 62
#define THRESHOLD 90
#define SIGNAL_CENTER_DEFAULT 138
volatile int16_t SIGNAL_CENTER = 138;

typedef struct {
    uint16_t energy;
    uint8_t zcr;
} Feature;

volatile uint8_t sample_ready = 0;
volatile uint8_t current_sample = 0;

ISR(TIMER1_COMPA_vect) {
    current_sample = ADC_read(0); // Read PA0
    sample_ready = 1;
}

void stream_features(Feature* features, uint8_t count) {
    char buffer[32];
    UART_print("START_DATA\n");
    for (uint8_t i = 0; i < count; i++) {
        sprintf(buffer, "%u,%u\n", features[i].energy, features[i].zcr);
        UART_print(buffer);
    }
    UART_print("END_DATA\n");
}

int main(void) {
    UART_init(MYUBRR);
    LCD_init();
    ADC_init();
    Timer1_init_8kHz();
    
    LCD_string("Trainer Ready");
    _delay_ms(1000);
    
    Feature features[TOTAL_FRAMES];
    uint8_t frame_index = 0;
    uint8_t sample_count = 0;
    
    uint32_t current_energy = 0;
    uint8_t last_sample = SIGNAL_CENTER;
    uint8_t current_zcr = 0;

    sei();

    while (1) {
        LCD_clear();
        LCD_string("Calibrating...");
        uint32_t sum = 0;
        for(int i=0; i<500; i++) {
            sum += ADC_read(0);
            _delay_us(100);
        }
        SIGNAL_CENTER = (int16_t)(sum / 500);

        LCD_clear();
        LCD_string("Waiting...");
        
        // Wait for threshold
        uint8_t triggered = 0;
        while (!triggered) {
            uint8_t s = ADC_read(0);
            int16_t diff = abs((int16_t)s - SIGNAL_CENTER);
            if (diff > THRESHOLD) {
                triggered = 1;
            }
        }
        
        LCD_clear();
        LCD_string("Recording...");
        
        Timer1_start();
        
        frame_index = 0;
        sample_count = 0;
        current_energy = 0;
        current_zcr = 0;
        
        while (frame_index < TOTAL_FRAMES) {
            if (sample_ready) {
                sample_ready = 0;
                
                int16_t val = (int16_t)current_sample - SIGNAL_CENTER;
                current_energy += abs(val);
                
                // ZCR calculation
                if (((int16_t)last_sample - SIGNAL_CENTER > 0 && val < 0) || 
                    ((int16_t)last_sample - SIGNAL_CENTER < 0 && val > 0)) {
                    current_zcr++;
                }
                last_sample = current_sample;
                
                sample_count++;
                if (sample_count >= FRAME_SIZE) {
                    features[frame_index].energy = (uint16_t)(current_energy / 4); // Scaling for 16-bit
                    features[frame_index].zcr = current_zcr;
                    
                    frame_index++;
                    sample_count = 0;
                    current_energy = 0;
                    current_zcr = 0;
                }
            }
        }
        
        Timer1_stop();
        
        LCD_clear();
        LCD_string("Sending...");
        stream_features(features, TOTAL_FRAMES);
        
        LCD_clear();
        LCD_string("Done!");
        _delay_ms(1000);
    }
}
