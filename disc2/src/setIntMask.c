/* identical to func_80086200 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile u16 *gInterruptMaskReg;

/* Sets the PS1 interrupt mask register and returns the previous mask value. */ u16 setIntMask(u16 newMask) {
    u16 previousMask;

    previousMask = *gInterruptMaskReg;
    *gInterruptMaskReg = newMask;
    return previousMask;
}
