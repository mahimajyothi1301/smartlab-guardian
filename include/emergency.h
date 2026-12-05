#ifndef SMARTLAB_EMERGENCY_H
#define SMARTLAB_EMERGENCY_H

#include "emergency_config.h"
#include "types.h"

/* Software output states shared with the emergency ISR, not electrical pin readback.
 * Volatile forces fresh reads; it does not make multi-step GPIO operations atomic. */
extern volatile u8 led1_state;
extern volatile u8 led2_state;

void LEDs_Init(void); /* Configures both LEDs and the buzzer, initially switching all off. */
void LED1_On(void);
void LED1_Off(void);
void LED2_On(void);
void LED2_Off(void);
void LEDs_AllOff(void);
void LEDS_AllOn(void);

void Buzzer_On(void);
void Buzzer_Off(void);

/* Enables falling-edge EINT0; its handler blocks until the physical reset sequence completes. */
void Emergency_Init(void);

#endif
