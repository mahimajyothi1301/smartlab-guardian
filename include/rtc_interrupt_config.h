#ifndef SMARTLAB_RTC_INTERRUPT_CONFIG_H
#define SMARTLAB_RTC_INTERRUPT_CONFIG_H

#define EXTINT_PIN_NUMBER 3U       /* P0.3; its PINSEL0 field begins at bit 3*2. */
#define EINT1_PIN_FUNC 0x000000C0U /* PINSEL0 bits 7:6 = 11 select EINT1 on P0.3. */
#define EINT1_VIC_CHNO 15U         /* VIC interrupt source number; distinct from vector slot 1. */

#endif
