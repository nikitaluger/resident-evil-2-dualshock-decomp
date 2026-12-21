/* identical to func_80094AB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80094A78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 func_80094E40(void);
s32 waitMdecOutSync(void);

s32 func_80094A6C(s32 arg0) {
    if (arg0 != 0) {
        return ((u32)func_80094E40() >> 24) & 1;
    }
    return waitMdecOutSync();
}
