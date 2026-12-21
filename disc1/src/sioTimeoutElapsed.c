/* The SIO baud-rate/tick timing runs on Timer 2. */
#define SIO_T2_COUNTER (*(volatile u16 *)0x1F801120)
#define SIO_T2_MODE    (*(volatile u16 *)0x1F801124)
#define SIO_T2_TARGET  (*(volatile u16 *)0x1F801128)

extern u32 gSioTimerStart;
extern u32 gSioTimeout;

/**
 * Returns whether gSioTimeout ticks have elapsed since gSioTimerStart was
 * latched, measured on the SIO Timer 2 counter: wraps the counter by the timer
 * target value (or a full 16 bits), scales by 8 when the timer runs from the /8
 * clock, then compares the elapsed count against the timeout.
 */
s32 sioTimeoutElapsed(void) {
    u32 counter;

    counter = SIO_T2_COUNTER & 0xFFFF;
    if (counter < gSioTimerStart) {
        if (SIO_T2_TARGET != 0) {
            counter += SIO_T2_TARGET;
        } else {
            counter += 0x10000;
        }
    }
    if ((SIO_T2_MODE & 0x200) != 0) {
        return (counter - gSioTimerStart) >= gSioTimeout;
    } else {
        return ((counter - gSioTimerStart) >> 3) >= gSioTimeout;
    }
}
