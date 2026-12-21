/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 *gIntMaskPtr;

/* Returns the 16-bit interrupt mask value pointed to by gIntMaskPtr. */ u16 getIntMask(void) {
    return *gIntMaskPtr;
}
