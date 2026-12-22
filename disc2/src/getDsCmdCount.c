/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 dsCmdCount;

/**
 * Returns the current DS/CD command counter used by XA and CD sync callbacks.
 */
s32 getDsCmdCount(void) {
    return dsCmdCount;
}
