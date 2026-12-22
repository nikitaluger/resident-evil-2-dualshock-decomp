/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 gCdIntrEventFlag;

/**
 * Returns the CD interrupt/event pending flag so CD wait routines can service pending callbacks.
 */
u16 cdGetIntrEventFlag(void) {
    return gCdIntrEventFlag;
}
