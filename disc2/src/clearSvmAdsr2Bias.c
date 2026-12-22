/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 g_svmAdsr2Bias;

/**
 * Clears the SVM (SPU voice manager) ADSR2 bias level to zero. Sequence track setup calls it when
 * resetting controllers, setting the damper, or starting a track, so a new voice's envelope starts
 * unbiased.
 */
void clearSvmAdsr2Bias(void) {
    g_svmAdsr2Bias = 0;
}
