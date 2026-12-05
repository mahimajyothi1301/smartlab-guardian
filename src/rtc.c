#include "rtc.h"

#include <LPC214x.h>

#include "lcd.h"
#include "lcd_config.h"
#include "rtc_config.h"
#include "types.h"

/* RTC DOW values are Sunday=0; each three-letter label includes space for its terminating NUL. */
static const char week[7][4] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

void RTC_Init(void)
{
    /* Treat enable+external-clock bits as the existing initialization marker.
     * This preserves battery-backed state but is not a full validity check of date/time fields. */
    if ((CCR & (RTC_ENABLE | RTC_CLKSRC)) != (RTC_ENABLE | RTC_CLKSRC))
    {
        CCR = RTC_RESET; /* Hold the tick counter in reset while selecting its time base. */

#if (CPU == LPC2129)
        PREINT = PREINT_VAL;   /* Whole peripheral-clock cycles in the LPC2129 divider. */
        PREFRAC = PREFRAC_VAL; /* Fractional divider correction for the 32768 Hz time base. */
        CCR = RTC_ENABLE;
#elif (CPU == LPC2148)
        CCR = 0x11; /* LPC2148: set counter enable and external 32.768 kHz clock source bits. */
#endif

        /* Seed the existing defaults whenever the initialization marker above is absent. */
        SetRTCTimeInfo(9, 30, 0);
        SetRTCDateInfo(22, 11, 2026);
        SetRTCDay(0); /* SUN */
    }
    else
    {
        CCR = RTC_ENABLE | RTC_CLKSRC;
    }
}

void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    /* Separate live reads can straddle a clock rollover; this is not a latched snapshot. */
    *hour = HOUR;
    *minute = MIN;
    *second = SEC;
}

void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    CmdLCD(GOTO_LINE1_POS0);
    CharLCD((hour / 10) + '0'); /* Tens digit; adding '0' converts a decimal digit to ASCII. */
    CharLCD((hour % 10) + '0'); /* Units digit; writing both digits preserves leading zeros. */
    CharLCD(':');
    CharLCD((minute / 10) + '0');
    CharLCD((minute % 10) + '0');
    CharLCD(':');
    CharLCD((second / 10) + '0');
    CharLCD((second % 10) + '0');
}

void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    *date = DOM;
    *month = MONTH;
    *year = YEAR;
}

void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    CmdLCD(GOTO_LINE2_POS0);
    CharLCD((date / 10) + '0');
    CharLCD((date % 10) + '0');
    CharLCD('/');
    CharLCD((month / 10) + '0');
    CharLCD((month % 10) + '0');
    CharLCD('/');
    U32LCD(year); /* Uses the full decimal year rather than only its last two digits. */
}

void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    /* Caller supplies valid ranges; writes do not stop the RTC or reset its fractional tick. */
    HOUR = hour;
    MIN = minute;
    SEC = second;
}

void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    /* Date fields are written as supplied; day-of-week is managed separately through SetRTCDay. */
    DOM = date;
    MONTH = month;
    YEAR = year;
}

void GetRTCDay(s32 *day)
{
    *day = DOW;
}

void DisplayRTCDay(u32 day)
{
    if (day > 6) /* Reject invalid indices before accessing the seven-entry weekday table. */
        day = 0;
    CmdLCD(GOTO_LINE1_POS0 + 9); /* Leave a blank column after the eight-character time field. */
    StrLCD(week[day]);
}

void SetRTCDay(u32 day)
{
    DOW = day;
}
