/* identical to getCdStatus (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 cdLastCommand;

/**
 * Returns the raw last CD command byte from cdLastCommand.
 */
u8 getCdLastCommandByte(void) {
    return cdLastCommand;
}
