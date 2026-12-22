/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 g_svmStereoSense;

/**
 * Selects stereo sound output by clearing g_svmStereoSense to 0 (a non-zero value means mono, so the
 * voice mixer folds left/right together). applySoundOutputMode calls it when the requested output mode
 * is not mono.
 */
void setVoiceStereoMode(void) {
    g_svmStereoSense = 0;
}
