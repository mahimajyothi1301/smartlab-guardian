#include "emergency.h"

#include "delay.h"
#include "lcd.h"
#include "lcd_config.h"

/* Main-loop display state can change asynchronously when EINT0 switches the lights off. */
volatile u8 led1_state = 0;
volatile u8 led2_state = 0;

void LEDs_Init(void)
{
    IODIR0 |= (1 << LED1_PIN) | (1 << LED2_PIN) | (1 << BUZZER_PIN); /* Active-high GPIO outputs. */
    LEDs_AllOff();
    Buzzer_Off();
}

void LED1_On(void)
{
    led1_state = 1;
    IOSET0 =
        (1 << LED1_PIN); /* Set-only register changes this output without rewriting other pins. */
}

void LED1_Off(void)
{
    led1_state = 0;
    IOCLR0 = (1 << LED1_PIN); /* Clear-only register drives the selected active-high light low. */
}

void LED2_On(void)
{
    led2_state = 1;
    IOSET0 = (1 << LED2_PIN);
}

void LED2_Off(void)
{
    led2_state = 0;
    IOCLR0 = (1 << LED2_PIN);
}

void LEDs_AllOff(void)
{
    led1_state = 0;
    led2_state = 0;
    IOCLR0 = (1 << LED1_PIN) | (1 << LED2_PIN); /* One hardware write clears both light outputs. */
}

void LEDS_AllOn(void)
{
    led1_state = 1;
    led2_state = 1;
    IOSET0 = (1 << LED1_PIN) | (1 << LED2_PIN);
}

void Buzzer_On(void)
{
    IOSET0 = (1 << BUZZER_PIN);
}

void Buzzer_Off(void)
{
    IOCLR0 = (1 << BUZZER_PIN);
}

void EINT0_ISR(void) __irq /* Keil ARM interrupt calling convention; vector is installed below. */
{
    /* Stop the outputs before any slow LCD operations.
     * This existing handler deliberately blocks inside IRQ context; normal execution is paused,
     * and no explicit IRQ nesting is enabled while waiting for acknowledgement. */
    LEDs_AllOff();
    Buzzer_On();

    /* 2. Re-sync LCD & display Emergency Alert immediately */
    InitLCD();
    CmdLCD(CLEAR_LCD);
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("!EMERGENCY STOP!");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("PRESS RESET SW  ");

    /* Release the emergency switch, then press and release the separate acknowledgement switch.
     * This is a software acknowledgement, not a reboot or a return to the login screen. */
    while (1)
    {
        if (RESET_SW_PRESSED && EMERG_SW_RELEASED)
        {
            delay_ms(30); /* Debounce acknowledgement before accepting it. */
            if (RESET_SW_PRESSED)
            {
                while (RESET_SW_PRESSED) /* Wait for release so a held switch cannot retrigger
                                            recovery. */
                    ;
                break;
            }
        }
    }

    /* Resume the interrupted code with lights off; authentication and lab hours are unchanged. */
    Buzzer_Off();
    CmdLCD(CLEAR_LCD);
    StrLCD("SYSTEM RESET    ");
    delay_ms(500);
    CmdLCD(CLEAR_LCD);

    EXTINT = (1 << 0); /* Clear EINT0 flag */
    VICVectAddr = 0;   /* End of interrupt */
}

void Emergency_Init(void)
{
    /* Configure Reset Switch (P0.2) as GPIO Input */
    PINSEL0 &= ~(3 << 4); /* P0.2 uses PINSEL0 bits 5:4; function 00 selects GPIO. */
    IO0DIR &= ~(1 << RESET_SW_PIN);

    /* Configure Emergency Switch (P0.1) as EINT0 */
    PINSEL0 &= ~(3 << 2);  /* Clear P0.1 function bits before selecting an alternate function. */
    PINSEL0 |= (3 << 2);   /* Function 11 connects P0.1 to EINT0. */
    EXTMODE |= (1 << 0);   /* Edge-sensitive */
    EXTPOLAR &= ~(1 << 0); /* Falling-edge triggered */
    EXTINT = (1 << 0);     /* Clear pending flag */

    VICIntSelect &= ~(1 << 14);    /* IRQ mode */
    VICVectCntl0 = (1 << 5) | 14;  /* Slot 0 (Highest Priority) -> EINT0 */
    VICVectAddr0 = (u32)EINT0_ISR; /* Store the 32-bit ARM handler address in vector slot 0. */
    VICIntEnable |=
        (1 << 14); /* Unmask external interrupt source 14 after installing its handler. */
}
