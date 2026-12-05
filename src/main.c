#include "delay.h"
#include "emergency.h"
#include "keypad.h"
#include "lab_hours.h"
#include "lcd.h"
#include "lcd_config.h"
#include "password.h"
#include "rc5.h"
#include "rtc.h"
#include "rtc_interrupts.h"

static void DisplayLEDStatus(void)
{
    CmdLCD(GOTO_LINE2_POS0 + 11); /* Reserve the last five columns; the date uses the first ten. */

    if (led1_state && led2_state)
    {
        StrLCD("12:ON");
    }
    else if (led1_state)
    {
        StrLCD("1:ON "); /* Trailing space overwrites a longer previous status. */
    }
    else if (led2_state)
    {
        StrLCD("2:ON ");
    }
    else
    {
        StrLCD("12:FF"); /* Existing five-character abbreviation for both lights being off. */
    }
}

static void ProcessRemoteCommand(void)
{
    u32 address, command; /* This application accepts any decoded handset address. */

    if (RC5_PIN != 0) /* High is idle; attempt decoding only when the receiver becomes active. */
    {
        return;
    }

    if (RC5_GetNewKey(&address,
                      &command)) /* Decoder rejects invalid frames and held-key repeats. */
    {
        switch (command)
        {
            case CMD_LED1_ON:
                LED1_On();
                break;
            case CMD_LED1_OFF:
                LED1_Off();
                break;
            case CMD_LED2_ON:
                LED2_On();
                break;
            case CMD_LED2_OFF:
                LED2_Off();
                break;
            case CMD_ALL_OFF:
                LEDs_AllOff();
                break;
            case CMD_ALL_ON:
                LEDS_AllOn();
                break;
            default: /* Valid RC5 commands outside the configured light mapping have no action. */
                break;
        }

        DisplayLEDStatus();
    }

    RC5_WaitIdle(); /* Consume the rest of the transmission before looking for another frame. */
}

int main(void)
{
    static const char login_message[] = " PRESS ANY KEY TO LOGIN ";
    const u8 message_length = sizeof(login_message) - 1; /* Do not scroll the terminating NUL. */
    s32 hour, minute, second, date, month, year, day;
    s32 previous_second = -1; /* Invalid RTC second forces the first display refresh. */
    u8 access_granted = 0;    /* Authentication remains valid until a real reboot. */
    u8 time_over_shown = 0; /* Show the two-second closing notice only once per closed interval. */
    u8 scroll_index = 0;
    u8 i;

    LEDs_Init();
    RTC_Init();
    InitLCD();
    InitKPM();
    RC5_Init();
    Emergency_Init(); /* Emergency handling is enabled even before login. */
    InitEINT1();      /* IRQ only records requests; the locked branch discards them. */

    while (1)
    {
        if (!access_granted) /* Locked state: show the clock/login prompt, but never accept IR
                                control. */
        {
            LEDs_AllOff();
            rtc_edit_flag = 0; /* Discard RTC-edit requests observed before successful login. */
            GetRTCTimeInfo(&hour, &minute, &second);

            if (second !=
                previous_second) /* Refresh the LCD and advance the text once per second. */
            {
                previous_second = second;
                DisplayRTCTime(hour, minute, second);
                GetRTCDay(&day);
                DisplayRTCDay(day);
                CmdLCD(GOTO_LINE2_POS0);

                for (i = 0; i < LCD_COLUMNS; i++)
                {
                    CharLCD(
                        login_message[(scroll_index + i) % message_length]); /* Wrap at text end. */
                }

                scroll_index = (scroll_index + 1) % message_length;
            }

            if (ColScan() == 0)
            {
                while (ColScan() == 0) /* Release the wake-up key; it is not a password digit. */
                {
                }
                delay_ms(20); /* Allow mechanical switch bounce to settle before password entry. */

                if (PasswordCheck())
                {
                    CmdLCD(CLEAR_LCD);
                    StrLCD("ACCESS GRANTED");
                    delay_ms(1000);
                    CmdLCD(CLEAR_LCD);
                    access_granted =
                        1; /* Authentication alone does not bypass lab-hour restrictions. */
                    time_over_shown = 0;
                }
                else
                {
                    CmdLCD(CLEAR_LCD);
                    StrLCD("WRONG PASSWORD");
                    delay_ms(1000);
                    CmdLCD(CLEAR_LCD);
                }

                previous_second =
                    -1; /* Restore the live clock after password feedback clears it. */
            }

            continue; /* Skip every authenticated action while the system is locked. */
        }

        if (rtc_edit_flag == 1) /* Perform the blocking editor outside interrupt context. */
        {
            RTC_EditMenu();
            rtc_edit_flag = 0;
            time_over_shown = 0;
            CmdLCD(CLEAR_LCD);
            previous_second =
                -1; /* The menu overwrote the LCD, so redraw even in the same second. */
        }

        if (IsWithinLabHours()) /* Opening is inclusive; closing is exclusive. */
        {
            time_over_shown =
                0; /* Re-arm the closing notice when the lab becomes available again. */
            GetRTCTimeInfo(&hour, &minute, &second);

            if (second != previous_second)
            {
                previous_second = second;
                DisplayRTCTime(hour, minute, second);
                GetRTCDay(&day);
                DisplayRTCDay(day);
                GetRTCDateInfo(&date, &month, &year);
                DisplayRTCDate(date, month, year);
                DisplayLEDStatus();
            }

            ProcessRemoteCommand(); /* Only this authenticated, within-hours path controls lights.
                                     */
            continue;
        }

        LEDs_AllOff(); /* Outside hours, enforce the off state on every main-loop iteration. */

        if (!time_over_shown)
        {
            time_over_shown = 1;
            CmdLCD(CLEAR_LCD);
            StrLCD("LAB TIME OVER");
            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("LIGHTS TURNED OFF");
            delay_ms(2000); /* Brief full-screen notice, then return to a live clock display. */
            CmdLCD(CLEAR_LCD);
            previous_second = -1;
        }

        GetRTCTimeInfo(&hour, &minute, &second);

        if (second != previous_second)
        {
            previous_second = second;
            DisplayRTCTime(hour, minute, second);
            GetRTCDay(&day);
            DisplayRTCDay(day);
            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("LAB TIME OVER");
        }

        if (RC5_PIN == 0) /* Drain out-of-hours IR traffic without executing its commands. */
        {
            RC5_WaitIdle();
        }
    }
}
