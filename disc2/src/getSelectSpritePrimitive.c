/* identical to func_80092F84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 parseTimHeader(s32, s32);                        /* extern */
extern s32 D_800C4018;

s32 getSelectSpritePrimitive(s32 arg0) {
    s32 temp_v0;

    temp_v0 = parseTimHeader(D_800C4018, arg0);
    if (temp_v0 == -1) {
        return 0;
    }
    D_800C4018 += temp_v0 * 4;
    return arg0;
}
