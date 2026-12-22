/* identical to resetCdXaState in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Partial candidate from function #21474836494 in project #5; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gGameStatusFlag[];
extern s8 gCdXaRtnNo[];
extern s8 gCdUseMode[];
extern s8 gCdTimeCtr[];

/**
 * Resets the CD/XA state: clears the XA return code, the CD use-mode and time counter, and drops the
 * 0x20 bit from the game status word.
 */
void resetCdXaState(void) {
    gCdUseMode[0] = 0;
    gCdXaRtnNo[0] = 0;
    gCdTimeCtr[0] = 0;
    gGameStatusFlag[0] &= ~0x20;
}
