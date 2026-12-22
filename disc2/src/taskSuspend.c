/* identical to func_800320E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gTaskList[];

/**
 * Suspends the task in slot taskIndex by setting bit 0x40 in the slot's status word. The scheduler
 * skips a suspended task until the bit is cleared (taskSignal).
 */
void taskSuspend(s32 taskIndex) {
    s32 offset;

    offset = taskIndex << 7;
    *(u16 *) (gTaskList + offset) = *(u16 *) (gTaskList + offset) | 0x40;
}


