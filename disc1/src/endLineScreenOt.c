/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800DFD6C;
extern s32 *D_800DFD70;

void endLineScreenOt(void) {
    *D_800DFD70 = (*D_800DFD70 & 0xFF000000) | (D_800DFD6C & 0xFFFFFF);
}
