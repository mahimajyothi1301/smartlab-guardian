#ifndef SMARTLAB_LCD_CONFIG_H
#define SMARTLAB_LCD_CONFIG_H

/* HD44780 commands. */
#define CLEAR_LCD 0x01U       /* Clears DDRAM and returns the cursor to the first position. */
#define RET_CUR_HOME 0x02U    /* Returns cursor/display shift to home without clearing DDRAM. */
#define SHIFT_CUR_RIGHT 0x06U /* Entry mode: increment cursor after writes; no display shift. */
#define SHIFT_CUR_LEFT 0x07U  /* Entry mode: increment cursor and shift display after writes. */
#define DSP_OFF 0x08U
#define DSP_ON_CUR_OFF 0x0CU
#define DSP_ON_CUR_ON 0x0EU
#define DSP_ON_CUR_BLINK 0x0FU
/* Legacy names: these commands move the cursor, not the display contents. */
#define SHIFT_DISP_LEFT 0x10U
#define SHIFT_DISP_RIGHT 0x14U
#define MODE_8BIT_1LINE 0x30U
#define MODE_4BIT_1LINE 0x20U
#define MODE_8BIT_2LINE 0x38U
#define MODE_4BIT_2LINE 0x28U
#define GOTO_LINE1_POS0 0x80U /* DDRAM base address for row 1. */
#define GOTO_LINE2_POS0 0xC0U
#define GOTO_LINE3_POS0 0x94U /* For compatible four-row displays; unused on the 16x2 module. */
#define GOTO_LINE4_POS0 0xD4U /* For compatible four-row displays; unused on the 16x2 module. */
/* Select custom-character memory instead of display text memory. */
#define GOTO_CGRAM_START 0x40U

#define LCD_DATA 8U     /* P0.8-P0.15: consecutive D0-D7 data lines, starting at bit 8. */
#define LCD_RS 16U      /* P0.16: low selects instructions; high selects character/glyph data. */
#define LCD_RW 18U      /* P0.18: held low for writes; this driver does not poll the busy flag. */
#define LCD_EN 17U      /* P0.17: falling edge latches the data bus. */
#define LCD_COLUMNS 16U /* Physical row width used by the scrolling login message. */

#endif
