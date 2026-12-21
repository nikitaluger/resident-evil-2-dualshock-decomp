/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 *gInterruptMaskReg;

u16 func_800861A0(void) {
    return *gInterruptMaskReg;
}
