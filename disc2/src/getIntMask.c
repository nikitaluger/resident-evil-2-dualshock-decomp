/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 *gInterruptMaskReg;

/**
 * Returns the current value of the PS1 interrupt mask register (I_MASK) read through
 * gInterruptMaskReg; the counterpart of setIntMask.
 */
u16 getIntMask(void) {
    return *gInterruptMaskReg;
}
