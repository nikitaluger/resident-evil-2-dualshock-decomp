/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 g_cdLastStatus;

/**
 * Returns the last CD drive status byte cached in g_cdLastStatus. The CD command and interrupt
 * handlers use it to see how the previous drive command finished.
 */
u8 getCdLastStatus(void) {
    return g_cdLastStatus;
}
