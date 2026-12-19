/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800ACDAC;

s32 func_80086DFC(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_800ACDAC;
    D_800ACDAC = arg0;
    return temp_v0;
}
