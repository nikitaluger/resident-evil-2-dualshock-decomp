/* identical to func_80085FE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 gTickCount;
extern s32 gVsyncTimeoutStr;
s32 cdPrintError(s32 *arg0, s32 arg1);
s32 syscallB0(s32 arg0);
s32 syscallC0(s32 arg0, s32 arg1);

/* Waits for the vblank tick to reach tickTarget, counting down a timeout.
 * On timeout, reports a VSync timeout error and resets the timer/CD. */
s32 setTimerIrq(s32 tickTarget, s32 timeout) {
    volatile s32 timeoutLeft;

    timeout <<= 0xF;
    timeoutLeft = timeout;
    if (gTickCount < tickTarget) {
        do {
            timeoutLeft -= 1;
            if (timeoutLeft == -1) {
                cdPrintError(&gVsyncTimeoutStr, timeout);
                syscallB0(0);
                syscallC0(3, 0);
                return;
            }
        } while (gTickCount < tickTarget);
    }
}
