/* identical to func_80094A78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 readMdecCtrl(void);
s32 waitMdecSync(void);

/**
 * Returns MDEC sync status: mode 0 blocks until ready, nonzero polls the MDEC control busy bit.
 */
s32 mdecSync(s32 mode) {
    if (mode != 0) {
        return ((u32)readMdecCtrl() >> 0x1D) & 1;
    }
    return waitMdecSync();
}
