/* identical to func_8003210C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_800320E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gTaskList[];

void taskSignal(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 << 7;
    *(u16 *) (gTaskList + temp_a0) = *(u16 *) (gTaskList + temp_a0) & 0xFFBF;
}




