/* identical to func_8009599C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800C3934;

s32 func_80095954(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 >= 3) {
        return 0;
    }
    *(s16 *)((temp_v1 * 0x10) + D_800C3934) = 0;
    return 1;
}
