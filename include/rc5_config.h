#ifndef SMARTLAB_RC5_CONFIG_H
#define SMARTLAB_RC5_CONFIG_H

#include <LPC214x.h>

#define TSOP_PIN 20U                        /* P0.20: demodulated IR receiver output. */
#define RC5_PIN ((IO0PIN >> TSOP_PIN) & 1U) /* Live logic level: high is idle, low is active. */

#define RC5_T 1778U /* Approximate full RC5 Manchester bit duration, in microseconds. */
#define RC5_H 889U  /* Half-bit spacing, in microseconds. */
#define RC5_Q 444U  /* Quarter-bit sampling offset, in microseconds. */
#define STEP_US 20U /* Polling resolution used by edge and idle waits. */

/* Application-specific command mapping; it must match the handset being used. */
#define CMD_ALL_OFF 0U
#define CMD_LED1_ON 1U
#define CMD_LED1_OFF 2U
#define CMD_LED2_ON 3U
#define CMD_LED2_OFF 4U
#define CMD_ALL_ON 5U

#endif
