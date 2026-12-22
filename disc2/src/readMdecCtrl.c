/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gMdecCtrl;

/**
 * Reads and returns the raw MDEC control/status register value. Callers use its bit fields to poll
 * MDEC busy and output-ready state.
 */
s32 readMdecCtrl(void) {
    return *gMdecCtrl;
}
