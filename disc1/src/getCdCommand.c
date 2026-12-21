/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdCommand;

/* Returns the current CD command byte set by the CD command dispatcher. */ u8 getCdCommand(void) {
    return gCdCommand;
}
