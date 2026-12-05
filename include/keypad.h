#ifndef SMARTLAB_KEYPAD_H
#define SMARTLAB_KEYPAD_H

#include "types.h"

/* Requires board configuration/pull-ups that leave unpressed columns high. */
void InitKPM(void);
u8 ColScan(void);  /* Returns 0 for an active-low key press, 1 for idle columns. */
u8 RowCheck(void); /* Returns row 0-3, or 4 if no row matches; restores all rows low. */
u8 ColCheck(void); /* Returns column 0-3, or 4 if every column reads high. */
u8 KeyScan(void);  /* Blocks through press/release; returns the character or 0xFF after bounce. */
u32 ReadNum(void); /* Decimal entry: C deletes the last digit; # submits. No overflow check. */

/* Reads up to four masked digits: C deletes, * clears, # submits.
 * Writes through both pointers; currently blocks without a timeout and returns 1 on submit. */
int pswd_ReadNum2(u32 *num, u8 *lastKey);

#endif
