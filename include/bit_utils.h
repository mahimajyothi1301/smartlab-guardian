#ifndef SMARTLAB_BIT_UTILS_H
#define SMARTLAB_BIT_UTILS_H

#include "types.h"

/* Register arguments must be simple lvalues: read-modify-write macros evaluate them twice.
 * These operations preserve other bits, but are not atomic against interrupt updates.
 * Keep each continuation backslash as the final character on its line. */
#define WRITEBYTE(word, start_bit, byte)                                                           \
    ((word) = ((word) & ~(0xFFU << (start_bit))) | (((u32)(byte) & 0xFFU) << (start_bit)))
/* Bit positions are zero-based; callers must keep the selected field within the word. */
#define READBIT(word, bit) (((word) >> (bit)) & 1U)
#define SETBIT(word, bit) ((word) |= (1U << (bit)))
/* Masking the input prevents an inverted row pattern from changing neighboring GPIO pins. */
#define WRITENIBBLE(word, start_bit, nibble)                                                       \
    ((word) = ((word) & ~(0x0FU << (start_bit))) | (((u32)(nibble) & 0x0FU) << (start_bit)))
#define READNIBBLE(word, start_bit) (((word) >> (start_bit)) & 0x0FU)

#endif
