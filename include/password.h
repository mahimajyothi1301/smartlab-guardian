#ifndef SMARTLAB_PASSWORD_H
#define SMARTLAB_PASSWORD_H

#include "types.h"

/* Blocking keypad/LCD login using the existing fixed numeric password.
 * Returns 1 for a match, 0 for failure; leading zeros are not distinguished. */
u32 PasswordCheck(void);

#endif
