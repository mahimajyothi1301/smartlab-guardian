#include "lcd.h"

#include <LPC214x.h>

#include "delay.h"
#include "lcd_config.h"

void WriteLCD(u8 byte)
{
    IOCLR0 = 1U << LCD_RW; /* Select write mode; the driver never reads the LCD busy flag. */
    IOPIN0 = (IOPIN0 & ~(0xFFU << LCD_DATA)) | ((u32)byte << LCD_DATA); /* Replace D0-D7 only. */
    IOSET0 = 1U << LCD_EN; /* Start the enable pulse after placing data on the bus. */
    delay_us(1);           /* Meet the HD44780 minimum enable-high timing. */
    IOCLR0 = 1U << LCD_EN; /* Falling enable edge latches the selected command or data byte. */
    delay_ms(2);           /* Fixed settling time also covers slow clear/home commands. */
}

void CmdLCD(u8 cmd)
{
    IOCLR0 = 1U << LCD_RS; /* RS=0 directs the next byte to the instruction register. */
    WriteLCD(cmd);
}

void InitLCD(void)
{
    IODIR0 |=
        (0xFFU << LCD_DATA) | (1U << LCD_RS) | (1U << LCD_RW) | (1U << LCD_EN); /* GPIO outputs. */

    delay_ms(15); /* Allow the LCD supply and internal controller to stabilize. */
    /* Repeated function-set commands recover the 8-bit interface after power-up. */
    CmdLCD(MODE_8BIT_1LINE);
    delay_ms(4);
    delay_us(100);
    CmdLCD(MODE_8BIT_1LINE);
    delay_us(100);
    CmdLCD(MODE_8BIT_1LINE);
    CmdLCD(MODE_8BIT_2LINE);
    CmdLCD(DSP_ON_CUR_OFF);
    CmdLCD(CLEAR_LCD);
    CmdLCD(SHIFT_CUR_RIGHT); /* Legacy name: 0x06 actually enables cursor increment after writes. */
}

void CharLCD(u8 ascii_value)
{
    IOSET0 = 1U << LCD_RS; /* RS=1 directs the next byte to display or custom-character memory. */
    WriteLCD(ascii_value);
}

void StrLCD(const char *text)
{
    while (*text) /* Text must be NUL-terminated; physical row boundaries are not enforced. */
    {
        CharLCD(*text++);
    }
}

void U32LCD(u32 value)
{
    u8 digits[10]; /* A 32-bit unsigned decimal number needs at most ten digits. */
    u8 count = 0;

    if (value == 0) /* The extraction loop below would otherwise emit no digits for zero. */
    {
        CharLCD('0');
        return;
    }

    while (value > 0)
    {
        digits[count++] = (value % 10) + '0'; /* Extract least-significant digits first as ASCII. */
        value /= 10;
    }

    while (count > 0)
    {
        CharLCD(digits[--count]); /* Reverse extraction order for normal left-to-right display. */
    }
}

void S32LCD(s32 value)
{
    u32 magnitude = (u32)value; /* Unsigned arithmetic can represent the magnitude of INT_MIN. */

    if (value < 0)
    {
        CharLCD('-');
        magnitude = 0U - magnitude; /* Defined unsigned wrap avoids signed-negation overflow. */
    }

    U32LCD(magnitude);
}

void F32LCD(f32 value, u8 decimal_places)
{
    u32 integer_part, i;

    if (value < 0.0F)
    {
        CharLCD('-');
        value = -value;
    }

    integer_part =
        (u32)value; /* Caller must provide a finite value within unsigned 32-bit range. */
    U32LCD(integer_part);
    CharLCD('.'); /* A decimal point is emitted even when decimal_places is zero. */

    for (i = 0; i < decimal_places; i++)
    {
        value =
            (value - integer_part) * 10; /* Move the next fractional digit into the integer part. */
        integer_part = (u32)value;
        CharLCD(integer_part +
                '0'); /* Truncate the next digit; no rounding or padding calculation. */
    }
}

void BuildCGRAM(const u8 *data, u8 byte_count)
{
    u32 i;

    CmdLCD(GOTO_CGRAM_START); /* Following data bytes describe glyph pixels, not visible text. */
    IOCLR0 = 1U << LCD_RW;
    IOSET0 = 1U << LCD_RS;

    for (i = 0; i < byte_count; i++)
    {
        WriteLCD(data[i]);
    }

    CmdLCD(GOTO_LINE1_POS0); /* Restore display-memory addressing before subsequent text writes. */
}
