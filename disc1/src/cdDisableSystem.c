extern s32 gCdReadyCallbackEnabled;
extern s32 cdMode;
extern s32 cdPhase;
void cdReset(void);

/**
 * Disables the CD ready callback and resets the CDROM controller. If the CD driver is in read mode
 * (cdMode == 2) with phase 0xB, it steps the driver back to mode 1.
 */
void cdDisableSystem(void) {
    gCdReadyCallbackEnabled = 0;
    cdReset();
    if (cdMode == 2) {
        s32 phase;

        phase = cdPhase;
        if (phase == 0xB) {
            cdMode = 1;
            cdPhase = phase;
        }
    }
}
