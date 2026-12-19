/* identical to func_80092408 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *D_800B278C;
extern s32 *D_800B2790;

s32 func_800923C0(s32 arg0) {
    *D_800B2790 = arg0 | 0x10000000;
    return *D_800B278C & 0xFFFFFF;
}
