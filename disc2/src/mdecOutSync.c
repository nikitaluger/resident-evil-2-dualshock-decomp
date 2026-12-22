/* identical to func_80094AB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80094A78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 readMdecCtrl(void);
s32 waitMdecOutSync(void);

/**
 * Returns MDEC output sync status: mode 0 blocks until ready, nonzero polls the MDEC output-ready bit.
 */
s32 mdecOutSync(s32 mode) {
    if (mode != 0) {
        return ((u32)readMdecCtrl() >> 24) & 1;
    }
    return waitMdecOutSync();
}
