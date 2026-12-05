#include "lab_hours.h"

#include "rtc.h"

/* Same-day boundaries live in RAM; the RTC editor can update them after login. */
u32 open_hour = 9;
u32 open_min = 0;
u32 close_hour = 21;
u32 close_min = 0;

u8 IsWithinLabHours(void)
{
    s32 hour, minute, second;

    GetRTCTimeInfo(&hour, &minute,
                   &second); /* Seconds are read but boundaries use whole minutes. */

    /* Compare hour first, then minute on ties: opening <= current time < closing.
     * Cast to the unsigned settings type after reading the RTC's nonnegative fields. */
    return (((u32)hour > open_hour || ((u32)hour == open_hour && (u32)minute >= open_min)) &&
            ((u32)hour < close_hour || ((u32)hour == close_hour && (u32)minute < close_min)));
}
