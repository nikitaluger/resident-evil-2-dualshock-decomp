/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdReadyCallbackEnabled;

/**
 * Enables the CD system by setting the ready-callback-enabled flag.
 */
void cdEnableSystem(void) {
    gCdReadyCallbackEnabled = 1;
}
