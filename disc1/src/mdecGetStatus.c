/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *pMdecCtrl;

/**
 * Returns the current MDEC control/status register value.
 */
s32 mdecGetStatus(void) {
    return *pMdecCtrl;
}
