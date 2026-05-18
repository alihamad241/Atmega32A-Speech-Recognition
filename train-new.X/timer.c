#include "timer.h"

void Timer1_init_8kHz(void) {
    // CTC mode (WGM12 = 1)
    TCCR1A = 0;
    TCCR1B = (1 << WGM12);
    // Set OCR1A for 8kHz @ 11.0592MHz
    // (11059200 / 8000) - 1 = 1381
    OCR1A = 1381;
}

void Timer1_start(void) {
    // Enable Compare Match A interrupt
    TIMSK |= (1 << OCIE1A);
    // Prescaler 1
    TCCR1B |= (1 << CS10);
    // Reset counter
    TCNT1 = 0;
}

void Timer1_stop(void) {
    // Disable interrupt
    TIMSK &= ~(1 << OCIE1A);
    // Stop clock
    TCCR1B &= ~(1 << CS12 | 1 << CS11 | 1 << CS10);
}

