#ifndef SMARTLAB_LCD_H
#define SMARTLAB_LCD_H

#include "types.h"

void WriteLCD(u8 byte); /* Raw 8-bit transfer; caller must select command/data mode first. */
void CmdLCD(u8 cmd);    /* Selects the instruction register before transferring the byte. */
void InitLCD(void);     /* Blocking HD44780 power-on sequence for the wired 8-bit interface. */
void CharLCD(u8 ascii_value);  /* Selects display-data mode; also accepts custom character codes. */
void StrLCD(const char *text); /* NUL-terminated text; does not clip at the physical row width. */
void U32LCD(u32 value);        /* Decimal output with no padding or leading zeros. */
void S32LCD(s32 value); /* Signed decimal output, including the minimum signed 32-bit value. */
void F32LCD(f32 value, u8 decimal_places); /* Truncates fractional digits instead of rounding. */
/* Copies glyph bytes into CGRAM, then returns the cursor to line 1, column 0.
 * The caller must provide valid glyph data and a byte count within CGRAM's 64-byte capacity. */
void BuildCGRAM(const u8 *data, u8 byte_count);

#endif
