/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 gInInterrupt;

/* Returns the CD-ROM data-transfer status word: 0 when the last command completed cleanly, nonzero on error/busy. */ u16 getCdDataStatus(void) {
    return gInInterrupt;
}
