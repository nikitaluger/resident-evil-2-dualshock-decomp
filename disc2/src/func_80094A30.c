/* identical to func_80094A78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80094E40(void);
s32 func_80094D10(void);

s32 func_80094A30(s32 arg0) {
    if (arg0 != 0) {
        return ((u32)func_80094E40() >> 0x1D) & 1;
    }
    return func_80094D10();
}
