/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800C3978;

s32 func_8009599C(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 >= 3) {
        return 0;
    }
    *(s16 *)((temp_v1 * 0x10) + D_800C3978) = 0;
    return 1;
}
