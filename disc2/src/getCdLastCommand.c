/* identical to func_8008ACA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
u8 readCdLastCommand(void); /* matched callee */
/**
 * Returns the last CD command issued, masked to its low 8 bits. libcd-style accessor for the CD
 * driver's command bookkeeping.
 */
s32 getCdLastCommand(void) {
    return readCdLastCommand() & 0xFF;
}
