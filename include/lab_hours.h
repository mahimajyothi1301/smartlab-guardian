#ifndef SMARTLAB_LAB_HOURS_H
#define SMARTLAB_LAB_HOURS_H

#include "types.h"

/* RAM-only settings shared by the main loop and boundary editor; reboot restores defaults. */
extern u32 open_hour;  /* Opening hour, 0-23. */
extern u32 open_min;   /* Opening minute, 0-59. */
extern u32 close_hour; /* Closing hour, 0-23; must follow the opening time on the same day. */
extern u32 close_min;  /* Closing minute, 0-59. */

/* Reads the RTC and returns 1 in [opening, closing), otherwise 0.
 * Seconds do not affect the minute-based boundaries; overnight hours are not supported. */
u8 IsWithinLabHours(void);

#endif
