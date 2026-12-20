/* adapted from similar verified C in func_800320E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gCdAsyncSlots[];

void func_8003210C(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 << 7;
    *(u16 *) (gCdAsyncSlots + temp_a0) = *(u16 *) (gCdAsyncSlots + temp_a0) & 0xFFBF;
}




