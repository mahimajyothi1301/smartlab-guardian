#ifndef SMARTLAB_RTC_INTERRUPTS_H
#define SMARTLAB_RTC_INTERRUPTS_H

#include "types.h"

void InitEINT1(void); /* Configures falling-edge RTC-edit requests on P0.3/EINT1. */

/* Menus block on keypad input and must run in the main loop, not in an ISR. */
void RTC_EditMenu(void);
void EditRTC(void); /* Validates individual fields, but not month/day/leap-year combinations. */
void EditLabBoundary(void); /* Keeps opening strictly before closing on the same day. */

/* Set by EINT1 and cleared by the main loop; only a request flag crosses the IRQ boundary. */
extern volatile u32 rtc_edit_flag;

#endif
