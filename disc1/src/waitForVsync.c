extern char vsyncTimeoutMsg[];
s32 biosB0Printf(char *fmt, s32 arg);
s32 changeClearPad(s32 arg0);
s32 changeClearRCnt(s32 arg0, s32 arg1);

/**
 * Waits until vsyncCount reaches `target`. `timeout` is scaled by 0x8000 and
 * counted down once per vsync; if it runs out first, prints the VSync timeout
 * message and clears the pad and RCnt(3) callbacks. Called from vsyncService.
 */
s32 waitForVsync(s32 target, s32 timeout) {
    volatile s32 timeoutCount;

    timeout <<= 0xF;
    timeoutCount = timeout;
    if (vsyncCount < target) {
        do {
            timeoutCount -= 1;
            if (timeoutCount == -1) {
                biosB0Printf(vsyncTimeoutMsg, timeout);
                changeClearPad(0);
                changeClearRCnt(3, 0);
                return;
            }
        } while (vsyncCount < target);
    }
}
