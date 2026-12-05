#include "keypad.h"

#include <LPC214x.h>

#include "bit_utils.h"
#include "delay.h"
#include "keypad_config.h"
#include "lcd.h"
#include "lcd_config.h"

/* Physical row/column coordinates map to the printed characters on the 4x4 keypad. */
static const u8 keypad_layout[4][4] = {
    {'1', '2', '3', 'A'}, {'4', '5', '6', 'B'}, {'7', '8', '9', 'C'}, {'*', '0', '#', 'D'}};

void InitKPM(void)
{
    WRITENIBBLE(IODIR1, ROW0, 15); /* Configure P1.16-P1.19 as row outputs only. */
}

u8 ColScan(void)
{
    return (READNIBBLE(IOPIN1, COL0) < 15) ? 0 : 1; /* Any low column indicates a pressed key. */
}

u8 RowCheck(void)
{
    u8 row;

    for (row = 0; row < 4; row++)
    {
        WRITENIBBLE(IOPIN1, ROW0, ~(1U << row)); /* Drive one row low; keep the other three high. */

        if (!ColScan())
        {
            break;
        }
    }

    WRITENIBBLE(IOPIN1, ROW0, 0); /* All-low rows allow ColScan to detect a key on any row. */
    return row;
}

u8 ColCheck(void)
{
    u8 column;

    for (column = 0; column < 4; column++)
    {
        if (READBIT(IOPIN1, COL0 + column) == 0) /* Return the first active-low column. */
        {
            break;
        }
    }

    return column;
}

u8 KeyScan(void)
{
    u8 row, column, key = 0xFF; /* 0xFF means the initial press did not survive debounce. */

    while (ColScan()) /* Intentionally blocking: there is no keypad inactivity timeout. */
    {
    }
    delay_ms(20); /* Ignore rapid contact changes immediately after the initial press. */

    if (ColScan() == 0)
    {
        row = RowCheck();
        column = ColCheck();

        if (row < 4 && column < 4) /* Failed scans return 4; reject them before array indexing. */
        {
            key = keypad_layout[row][column];
        }

        while (ColScan() == 0) /* One key event per press/release, rather than held-key repeats. */
        {
        }
        delay_ms(20);
    }

    return key;
}

u32 ReadNum(void)
{
    u32 key, value = 0; /* Numeric menus store a value, not its original string or digit count. */

    while (1)
    {
        key = KeyScan();

        if (key >= '0' && key <= '9')
        {
            value =
                (value * 10) + (key - '0'); /* Append a decimal digit; overflow is not checked. */
            CmdLCD(GOTO_LINE2_POS0);
            U32LCD(value);
        }
        else if (key == 'C')
        {
            value /= 10;  /* Integer division discards the least-significant decimal digit. */
            CmdLCD(0x10); /* Move cursor left, erase that display cell, then move back over it. */
            CharLCD(' ');
            CmdLCD(0x10);
        }
        else if (key == '#')
        {
            return value;
        }
    }
}

int pswd_ReadNum2(u32 *num, u8 *lastKey)
{
    u32 count = 0; /* Track entered digits separately so even leading-zero digits occupy a cell. */

    *num = 0;

    while (1)
    {
        *lastKey = KeyScan();

        if (*lastKey == 0xFF) /* A bounced/invalid scan is not part of the password. */
        {
            continue;
        }

        if (*lastKey >= '0' && *lastKey <= '9' &&
            count < 4) /* Ignore extra digits after the fourth. */
        {
            *num = (*num * 10) + (*lastKey - '0');
            CmdLCD(GOTO_LINE2_POS0 + count);
            CharLCD('*'); /* Never echo the actual password digit to the LCD. */
            count++;
        }
        else if (*lastKey == 'C')
        {
            if (count > 0) /* Avoid moving before the first password cell or underflowing count. */
            {
                count--;
                *num /= 10; /* Remove the same digit from the stored numeric password. */
                CmdLCD(GOTO_LINE2_POS0 + count);
                CharLCD(' ');
                CmdLCD(GOTO_LINE2_POS0 + count);
            }
        }
        else if (*lastKey == '*')
        {
            count = 0;
            *num = 0;
            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("    "); /* Clear all four masked positions, including any previous digits. */
            CmdLCD(GOTO_LINE2_POS0);
        }
        else if (*lastKey == '#')
        {
            return 1; /* Submission succeeds as input even if empty; authentication is separate. */
        }
    }
}
