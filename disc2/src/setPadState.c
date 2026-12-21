/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800DFBCC;
extern s16 D_800DFBD0;

void setPadState(s32 arg0, s16 arg1) {
    D_800DFBCC = arg0;
    D_800DFBD0 = arg1;
}
