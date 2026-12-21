/* identical to func_80098774 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u32 g_sioTimerStart;
extern u32 g_sioTimeout;

/**
 * Returns non-zero when the SIO timer has exceeded the stored timeout threshold. Reads PS1 timer 1
 * registers, handling counter wraparound and the timer mode's divide/target behavior when comparing
 * elapsed ticks.
 */
s32 isSioTimeout(void) {
    u32 timerCount;

    timerCount = *(volatile u16 *)0x1F801120 & 0xFFFF;
    if (timerCount < g_sioTimerStart) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            timerCount += *(volatile u16 *)0x1F801128;
        } else {
            timerCount += 0x10000;
        }
    }
    if ((*(volatile u16 *)0x1F801124 & 0x200) != 0) {
        return (timerCount - g_sioTimerStart) >= g_sioTimeout;
    } else {
        return ((timerCount - g_sioTimerStart) >> 3) >= g_sioTimeout;
    }
}
