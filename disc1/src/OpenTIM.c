/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gTimReadPtr;

/* Sets the TIM read pointer to timAddr (gTimReadPtr) and returns 0, preparing a TIM texture read. */ s32 OpenTIM(s32 timAddr) {
    gTimReadPtr = timAddr;
    return 0;
}
