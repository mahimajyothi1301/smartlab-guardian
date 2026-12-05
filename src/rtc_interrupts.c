#include "rtc_interrupts.h"

#include <LPC214x.h>

#include "delay.h"
#include "keypad.h"
#include "lab_hours.h"
#include "lcd.h"
#include "lcd_config.h"
#include "rtc.h"
#include "rtc_interrupt_config.h"

volatile u32 rtc_edit_flag =
    0; /* ISR-to-main-loop request; multiple presses collapse into one flag. */

void EINT1_ISR(void) __irq
{
    rtc_edit_flag = 1; /* Defer blocking keypad/LCD work until the main loop handles the request. */
    EXTINT = (1 << 1); /* Clear EINT1 interrupt flag */
    VICVectAddr = 0;   /* End of interrupt */
}

void InitEINT1(void)
{
    PINSEL0 &=
        ~(3 << (EXTINT_PIN_NUMBER * 2)); /* Clear the two-bit alternate-function field for P0.3. */
    PINSEL0 |= EINT1_PIN_FUNC;

    VICIntSelect &= ~(1 << EINT1_VIC_CHNO); /* Route source 15 to IRQ rather than FIQ. */
    VICVectCntl1 =
        (1 << 5) | EINT1_VIC_CHNO; /* Enable vector slot 1 and assign the EINT1 source. */
    VICVectAddr1 =
        (unsigned)EINT1_ISR; /* Install the 32-bit ARM handler address before unmasking. */
    VICIntEnable |=
        (1 << EINT1_VIC_CHNO); /* Permit the configured source to request an interrupt. */

    EXTMODE |= (1 << 1);   /* EINT1 is edge-sensitive, not continuously level-sensitive. */
    EXTPOLAR &= ~(1 << 1); /* A high-to-low transition represents a switch press. */
    EXTINT = (1 << 1);     /* Write one to clear a pending request, not read-modify-write. */
}

static u32 GetValidInput(const char *prompt, const char *err_msg, u32 min_val, u32 max_val)
{
    u32 val;
    while (1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD(prompt);
        val = ReadNum(); /* Decimal keypad input terminates when the user presses #. */
        if (val >= min_val && val <= max_val) /* Endpoints are valid; invalid values re-prompt. */
            return val;

        CmdLCD(CLEAR_LCD);
        StrLCD(err_msg);
        delay_ms(500);
    }
}

static void DisplayCurrentSettings(void)
{
    s32 h, m, s;
    GetRTCTimeInfo(&h, &m, &s);

    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("RTC: ");
    CharLCD((h / 10) + '0');
    CharLCD((h % 10) + '0');
    CharLCD(':');
    CharLCD((m / 10) + '0');
    CharLCD((m % 10) + '0');
    CharLCD(':');
    CharLCD((s / 10) + '0');
    CharLCD((s % 10) + '0');

    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("LAB:"); /* The second row shows the current same-day opening-to-closing interval. */
    CharLCD((open_hour / 10) + '0');
    CharLCD((open_hour % 10) + '0');
    CharLCD(':');
    CharLCD((open_min / 10) + '0');
    CharLCD((open_min % 10) + '0');
    StrLCD("-");
    CharLCD((close_hour / 10) + '0');
    CharLCD((close_hour % 10) + '0');
    CharLCD(':');
    CharLCD((close_min / 10) + '0');
    CharLCD((close_min % 10) + '0');
    delay_ms(2000); /* Keep the settings summary visible before replacing it with menu choices. */
}

void RTC_EditMenu(void)
{
    u8 key;
    while (1)
    {
        DisplayCurrentSettings();

        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("1.EDIT RTC 3.EXT");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("2.LAB BOUNDARIES");

        key = KeyScan(); /* Menu navigation uses a single key press, not a #-terminated number. */
        switch (key)
        {
            case '1':
                EditRTC();
                break;
            case '2':
                EditLabBoundary();
                break;
            case '3':
                CmdLCD(CLEAR_LCD);
                StrLCD("EXIT RTC EDIT");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
                return;
            default:
                break;
        }
    }
}

void EditRTC(void)
{
    u8 key;
    s32 val, h, m, s, d, mo, y; /* Read existing fields so editing one preserves the others. */

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("1.HR2.MN3.SC4.D");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("5.DT6.MO7.YR8.X");

        key = KeyScan();
        switch (key)
        {
            case '1':
                val = GetValidInput("ENTER HOUR(0-23):", "INVALID HOUR", 0, 23);
                GetRTCTimeInfo(&h, &m, &s);
                SetRTCTimeInfo(val, m, s); /* Replace only the hour after validating 0-23. */
                CmdLCD(CLEAR_LCD);
                StrLCD("HOUR UPDATED");
                delay_ms(500);
                break;

            case '2':
                val = GetValidInput("ENTER MIN(0-59):", "INVALID MIN", 0, 59);
                GetRTCTimeInfo(&h, &m, &s);
                SetRTCTimeInfo(h, val, s); /* Replace only minutes after validating 0-59. */
                CmdLCD(CLEAR_LCD);
                StrLCD("MIN UPDATED");
                delay_ms(500);
                break;

            case '3':
                val = GetValidInput("ENTER SEC(0-59):", "INVALID SEC", 0, 59);
                GetRTCTimeInfo(&h, &m, &s);
                SetRTCTimeInfo(h, m, val); /* Replace only seconds after validating 0-59. */
                CmdLCD(CLEAR_LCD);
                StrLCD("SEC UPDATED");
                delay_ms(500);
                break;

            case '4':
                val = GetValidInput("ENTER DAY(0-6):", "INVALID DAY", 0, 6);
                SetRTCDay(val); /* Weekday is an independently edited field, Sunday=0. */
                CmdLCD(CLEAR_LCD);
                StrLCD("DAY UPDATED");
                delay_ms(500);
                break;

            case '5':
                val = GetValidInput("ENTER DATE(1-31):", "INVALID DATE", 1, 31);
                GetRTCDateInfo(&d, &mo, &y);
                SetRTCDateInfo(val, mo, y); /* Checks 1-31 only, not the selected month's length. */
                CmdLCD(CLEAR_LCD);
                StrLCD("DATE UPDATED");
                delay_ms(500);
                break;

            case '6':
                val = GetValidInput("ENTER MON(1-12):", "INVALID MONTH", 1, 12);
                GetRTCDateInfo(&d, &mo, &y);
                SetRTCDateInfo(d, val,
                               y); /* Existing date is retained even if invalid in the new month. */
                CmdLCD(CLEAR_LCD);
                StrLCD("MONTH UPDATED");
                delay_ms(500);
                break;

            case '7':
                val = GetValidInput("YEAR(2000-2099):", "INVALID YEAR", 2000, 2099);
                GetRTCDateInfo(&d, &mo, &y);
                SetRTCDateInfo(d, mo, val); /* The editor limits years to 2000-2099. */
                CmdLCD(CLEAR_LCD);
                StrLCD("YEAR UPDATED");
                delay_ms(500);
                break;

            case '8':
                CmdLCD(CLEAR_LCD);
                StrLCD("EXIT EDIT MODE");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
                return;

            default:
                break;
        }
    }
}

void EditLabBoundary(void)
{
    u8 key;
    u32 temp_hour, temp_min;

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("1.OPEN 2.CLOSE");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("3.EXIT");

        key = KeyScan();
        switch (key)
        {
            case '1':
                temp_hour = GetValidInput("OPEN HOUR:", "INVALID HOUR", 0, 23);
                temp_min = GetValidInput("OPEN MIN:", "INVALID MIN", 0, 59);
                /* Require opening strictly before closing; equality/overnight intervals are
                 * rejected. */
                if ((temp_hour < close_hour) || (temp_hour == close_hour && temp_min < close_min))
                {
                    open_hour =
                        temp_hour; /* Commit the proposed pair only after both fields are valid. */
                    open_min = temp_min;
                    CmdLCD(CLEAR_LCD);
                    StrLCD("OPEN TIME SET");
                    delay_ms(500);
                }
                else
                {
                    CmdLCD(CLEAR_LCD);
                    StrLCD("INVALID BOUNDARY");
                    delay_ms(500);
                }
                break;

            case '2':
                temp_hour = GetValidInput("CLOSE HOUR:", "INVALID HOUR", 0, 23);
                temp_min = GetValidInput("CLOSE MIN:", "INVALID MIN", 0, 59);
                /* Compare hours first, then minutes for times within the same hour. */
                if ((temp_hour > open_hour) || (temp_hour == open_hour && temp_min > open_min))
                {
                    close_hour = temp_hour; /* Changes take effect when the main loop resumes. */
                    close_min = temp_min;
                    CmdLCD(CLEAR_LCD);
                    StrLCD("CLOSE TIME SET");
                    delay_ms(500);
                }
                else
                {
                    CmdLCD(CLEAR_LCD);
                    StrLCD("INVALID BOUNDARY");
                    delay_ms(500);
                }
                break;

            case '3':
                CmdLCD(CLEAR_LCD);
                StrLCD("EXIT BOUNDARY");
                delay_ms(500);
                return;

            default:
                break;
        }
    }
}
