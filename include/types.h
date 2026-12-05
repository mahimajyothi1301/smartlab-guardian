#ifndef SMARTLAB_TYPES_H
#define SMARTLAB_TYPES_H

/* These widths assume the LPC2148 ARM compiler's data model. */
typedef unsigned int u32; /* Unsigned 32-bit register values and counters. */
typedef unsigned char u8; /* Unsigned 8-bit characters, flags, and key codes. */
typedef signed char s8;   /* Signed 8-bit values; not interchangeable with plain char pointers. */
typedef int s32;          /* Signed 32-bit values, including negative display sentinels. */
typedef float f32;        /* Single-precision values used by the LCD number formatter. */
typedef unsigned short int u16; /* Unsigned 16-bit values. */

#endif
