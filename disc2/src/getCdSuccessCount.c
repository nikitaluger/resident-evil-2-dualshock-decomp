/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdSuccessCount;

/**
 * Returns the number of successful CD operations recorded so far.
 */
s32 getCdSuccessCount(void) {
    return gCdSuccessCount;
}
