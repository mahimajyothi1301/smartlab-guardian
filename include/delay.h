#ifndef SMARTLAB_DELAY_H
#define SMARTLAB_DELAY_H

#include "types.h"

/* Blocking delays; the board project must supply implementations calibrated to its clocks.
 * These routines are also called inside the emergency ISR, so they must work in IRQ context. */
void delay_us(u32 dlyus); /* Microseconds; RC5 decoding depends on this timing. */
void delay_ms(u32 dlyms); /* Milliseconds; used for LCD timing and keypad debounce. */
void delay_s(u32 dlys);   /* Seconds; available to board code, unused by the current application. */

#endif
