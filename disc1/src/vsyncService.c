extern volatile s32 *pGpuStatus;
extern volatile s32 *pTimer1Counter;
extern s32 lastTimer1Value;
extern s32 lastVsyncCount;
extern volatile s32 vsyncCount;

s32 waitForVsync(s32 arg0, s32 arg1);

/**
 * Vsync/field service: a negative argument returns the current vsync count, 1 returns elapsed timer
 * ticks, and other values wait for a target field (0 waits for the next one) before saving new timer
 * and count baselines.
 */
s32 vsyncService(s32 arg0) {
    s32 gpuStatus;
    s32 elapsedTicks;
    s32 targetCount;
    s32 tmp;

    gpuStatus = *pGpuStatus;
    elapsedTicks = (*pTimer1Counter - lastTimer1Value) & 0xFFFF;
    if (arg0 < 0) {
        return vsyncCount;
    }
    if (arg0 == 1) {
        return elapsedTicks;
    }
    if (arg0 > 0) {
        tmp = lastVsyncCount - 1;
        targetCount = tmp + arg0;
    } else {
        targetCount = lastVsyncCount;
    }
    waitForVsync(targetCount, arg0 > 0 ? arg0 - 1 : 0);
    gpuStatus = *pGpuStatus;
    waitForVsync(vsyncCount + 1, 1);
    if ((gpuStatus & 0x400000) && ((gpuStatus ^ *pGpuStatus) >= 0)) {
        do {
        } while (!((gpuStatus ^ *pGpuStatus) & 0x80000000));
    }
    lastVsyncCount = vsyncCount;
    tmp = elapsedTicks;
    lastTimer1Value = *pTimer1Counter;
    return tmp;
}
