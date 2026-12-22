/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdLastCommand;

/**
 * Returns the raw last CD command byte issued to the drive, without masking. Used by getCdLastCommand.
 */
u8 readCdLastCommand(void) {
    return gCdLastCommand;
}
