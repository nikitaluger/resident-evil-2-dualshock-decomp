/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 g_svmAdsr2Bias;

/**
 * Enables the SVM ADSR2 bias by setting it to 2. Used by MIDI damper-pedal handling when the damper is
 * pressed (value >= 0x40).
 */
void setSvmAdsr2Bias(void) {
    g_svmAdsr2Bias = 2;
}
