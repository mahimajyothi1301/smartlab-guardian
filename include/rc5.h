#ifndef SMARTLAB_RC5_H
#define SMARTLAB_RC5_H

#include "rc5_config.h"
#include "types.h"

void RC5_Init(void); /* Leaves the active-low IR receiver pin as a GPIO input. */
/* Writes decoded address/command and returns 1 only for a new frame identity.
 * Repeated frames with the same address, command, and toggle bit are suppressed.
 * Output values must not be used when the return value is 0. */
u8 RC5_GetNewKey(u32 *address, u32 *command);
void RC5_WaitIdle(void); /* Blocks until the receiver stays high for about 4 ms; no timeout. */

#endif
