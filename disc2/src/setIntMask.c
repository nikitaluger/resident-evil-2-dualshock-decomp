/* identical to func_80086200 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile u16 *gInterruptMaskReg;

u16 setIntMask(u16 arg0) {
    u16 temp_v0;

    temp_v0 = *gInterruptMaskReg;
    *gInterruptMaskReg = arg0;
    return temp_v0;
}
