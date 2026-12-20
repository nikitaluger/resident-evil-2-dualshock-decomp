/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 readTimHeader(s32, s32);                        /* extern */
extern s32 D_800C4060;

s32 ReadTIM(s32 arg0) {
    s32 temp_v0;

    temp_v0 = readTimHeader(D_800C4060, arg0);
    if (temp_v0 == -1) {
        return 0;
    }
    D_800C4060 += temp_v0 * 4;
    return arg0;
}
