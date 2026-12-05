#ifndef SMARTLAB_RTC_CONFIG_H
#define SMARTLAB_RTC_CONFIG_H

#define FOSC 12000000   /* Board oscillator frequency in Hz; clock setup is supplied externally. */
#define CCLK (FOSC * 5) /* Assumes PLL multiplication to a 60 MHz CPU clock. */
#define PCLK (CCLK / 4) /* Assumes a peripheral clock divider of four, giving 15 MHz. */

/* LPC2129 peripheral-clock divider values for a 32768 Hz RTC time base. */
#define PREINT_VAL ((int)((PCLK / 32768) - 1))
#define PREFRAC_VAL (PCLK - ((PREINT_VAL + 1) * 32768))

#define RTC_ENABLE (1 << 0) /* CCR: enables the RTC counter. */
#define RTC_RESET (1 << 1)  /* CCR: holds the clock tick counter in reset. */
#define RTC_CLKSRC (1 << 4) /* CCR: selects the external 32.768 kHz clock on LPC2148. */

#define LPC2129 0
#define LPC2148 1
/* Select the initialization branch; the current device headers target LPC2148. */
#define CPU LPC2148

#endif
