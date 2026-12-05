#ifndef SMARTLAB_EMERGENCY_CONFIG_H
#define SMARTLAB_EMERGENCY_CONFIG_H

#include <LPC214x.h>

#define LED1_PIN 21U    /* P0.21: active-high output for lab light 1. */
#define LED2_PIN 22U    /* P0.22: active-high output for lab light 2. */
#define BUZZER_PIN 23U  /* P0.23: active-high emergency alarm output. */
#define EINT0_PIN 1U    /* P0.1: active-low emergency switch, using alternate function EINT0. */
#define RESET_SW_PIN 2U /* P0.2: active-low GPIO acknowledgement switch, not an MCU reset. */

/* Read switches live rather than caching them while the emergency handler waits. */
#define RESET_SW_PRESSED (((IO0PIN >> RESET_SW_PIN) & 1U) == 0U)
#define EMERG_SW_RELEASED (((IO0PIN >> EINT0_PIN) & 1U) == 1U)

#endif
