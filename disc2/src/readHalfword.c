/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/**
 * Returns the 16-bit value stored at src (an unsigned halfword load). It is the small accessor the
 * MDEC register/command helpers use to read the low halfword of a control word.
 */
u16 readHalfword(u16 *src) {
    return *src;
}
