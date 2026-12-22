/* identical to func_8003210C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_800320E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gTaskList[];

/**
 * Clears bit 0x40 in the specified task slot's flags word within gTaskList.
 */
void taskSignal(s32 taskIndex) {
    s32 taskOffset;

    taskOffset = taskIndex << 7;
    *(u16 *) (gTaskList + taskOffset) = *(u16 *) (gTaskList + taskOffset) & 0xFFBF;
}




