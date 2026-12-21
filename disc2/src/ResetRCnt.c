/* identical to func_8009599C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_rcntBase;

s32 ResetRCnt(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 >= 3) {
        return 0;
    }
    *(s16 *)((temp_v1 * 0x10) + g_rcntBase) = 0;
    return 1;
}
