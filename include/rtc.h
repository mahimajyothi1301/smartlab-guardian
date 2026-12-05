#ifndef SMARTLAB_RTC_H
#define SMARTLAB_RTC_H

#include "types.h"

void RTC_Init(
    void); /* Preserves an already-enabled external-clock RTC; otherwise seeds defaults. */
/* Getters write through caller-provided, non-null pointers; reads are not atomic snapshots. */
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second);
void DisplayRTCTime(u32 hour, u32 minute, u32 second); /* HH:MM:SS at row 1, column 0. */
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year);
void DisplayRTCDate(u32 date, u32 month, u32 year); /* DD/MM/year at row 2, column 0. */
/* Setters write registers directly; callers validate time ranges and calendar consistency. */
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second);
void SetRTCDateInfo(u32 date, u32 month, u32 year);
void GetRTCDay(s32 *day);    /* Day-of-week numbering is Sunday=0 through Saturday=6. */
void DisplayRTCDay(u32 day); /* Three-letter weekday at row 1, column 9; invalid input shows SUN. */
void SetRTCDay(u32 day);     /* Does not calculate the weekday automatically from the date. */

#endif
