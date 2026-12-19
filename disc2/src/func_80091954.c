/* identical to func_8009199C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800B26BC;
s32 func_80091954(s32 arg0, s32 arg1) {
    if ((u32) (D_800B26BC - 1) < 2U) {
        return ((arg1 & 0xFFF) << 0xC) | 0xE5000000 | (arg0 & 0xFFF);
    } else {
        return ((arg1 & 0x7FF) << 0xB) | 0xE5000000 | (arg0 & 0x7FF);
    }
}
