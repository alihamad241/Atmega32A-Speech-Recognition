#ifndef TIMER_H
#define TIMER_H

#include <avr/io.h>
#include <avr/interrupt.h>

void Timer1_init_8kHz(void);
void Timer1_start(void);
void Timer1_stop(void);

#endif
