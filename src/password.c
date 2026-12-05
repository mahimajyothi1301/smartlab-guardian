#include "password.h"

#include "delay.h"
#include "keypad.h"
#include "lcd.h"
#include "lcd_config.h"

u32 PasswordCheck(void)
{
    u32 pwd = 0; /* Numeric storage means leading zeros do not remain distinct. */
    u8 lastKey;  /* Keypad reader reports the final key through this output parameter. */
    u32 status;

    CmdLCD(CLEAR_LCD);
    StrLCD("ENTER PASSWORD:");
    CmdLCD(GOTO_LINE2_POS0);

    status =
        pswd_ReadNum2(&pwd, &lastKey); /* Blocks while digits are entered, edited, and submitted. */

    if (status ==
        0) /* Failure path retained; the current keypad reader has no timeout and returns 1. */
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("TIME OUT");
        delay_ms(1000);
        return 0;
    }

    CmdLCD(CLEAR_LCD);
    if (pwd == 9999) /* Existing fixed firmware password; not persistent credential storage. */
    {
        StrLCD("PWD MATCH");
        delay_ms(
            1000); /* Keep the match result visible before the caller shows its login message. */
        return 1;
    }
    else
    {
        StrLCD("PWD FAIL");
        delay_ms(1000);
        return 0;
    }
}
