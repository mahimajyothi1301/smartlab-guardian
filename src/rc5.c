#include "rc5.h"

#include "delay.h"

/* Frame identity persists across polling calls so holding a remote key does not repeat actions. */
static u32 last_address = 0;
static u32 last_command = 0;
static u32 last_toggle = 0;
static u8 previous_key_valid =
    0; /* The first received frame must not match an uninitialized history. */

void RC5_Init(void)
{
    PINSEL1 &= ~(3 << 8);       /* Configure P0.20 as GPIO */
    IO0DIR &= ~(1 << TSOP_PIN); /* Set P0.20 as input */
}

static u8 WaitEdge(u32 lvl, u32 max_us)
{
    u32 t = 0; /* Elapsed polling delay in microseconds, excluding loop/interrupt overhead. */
    while (t < max_us)
    {
        if (RC5_PIN != lvl) /* Either polarity counts as an edge relative to the sampled level. */
            return 1;
        delay_us(STEP_US);
        t += STEP_US;
    }
    return 0; /* No transition occurred within the allowed polling interval. */
}

void RC5_WaitIdle(void)
{
    u32 t = 0;
    while (t < 4000) /* Require approximately 4 ms of uninterrupted high level. */
    {
        if (RC5_PIN == 0)
            t = 0; /* Any active-low pulse restarts the entire idle qualification period. */
        else
            t += STEP_US;
        delay_us(STEP_US);
    }
}

static u8 RC5_ReceiveFrame(u32 *address, u32 *command, u32 *toggle)
{
    u32 data = 1; /* Seed the first start bit; the loop shifts in the remaining 13 frame bits. */
    u32 i, lvl;

    delay_us(RC5_T -
             RC5_Q); /* Align decoding with the initial active-low detection in the main loop. */

    for (i = 0; i < 13; i++)
    {
        lvl = RC5_PIN;
        if (!WaitEdge(lvl, RC5_T)) /* A missing Manchester transition invalidates the frame. */
            return 0;

        delay_us(RC5_Q); /* Move away from the transition before sampling the decoded bit level. */

        if (RC5_PIN == 0)
            data =
                (data << 1) | 1; /* This receiver's low sampled half-bit represents logical one. */
        else
            data = (data << 1);

        delay_us(RC5_H); /* Advance half a bit before searching for the next transition. */
    }

    if (((data >> 12) & 1) !=
        1) /* Require the second start bit; extended RC5 commands are not decoded. */
        return 0;

    *toggle = (data >> 11) & 1;    /* Handset toggles this bit between separate key presses. */
    *address = (data >> 6) & 0x1F; /* Five-bit device address in frame bits 10:6. */
    *command = data & 0x3F;        /* Six-bit command in frame bits 5:0. */
    return 1;
}

u8 RC5_GetNewKey(u32 *address, u32 *command)
{
    u32 toggle;
    if (RC5_ReceiveFrame(address, command, &toggle))
    {
        /* Accept changed address/command or toggle; suppress only an exact previous identity. */
        if (!(previous_key_valid && *address == last_address && *command == last_command &&
              toggle == last_toggle))
        {
            last_address = *address;
            last_command = *command;
            last_toggle = toggle;
            previous_key_valid = 1;
            return 1;
        }
    }
    return 0; /* Invalid frames and repeated held-key frames both produce no application event. */
}
