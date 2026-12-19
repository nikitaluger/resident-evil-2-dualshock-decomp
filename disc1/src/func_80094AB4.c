/* adapted from similar verified C in func_80094A78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 func_80094E88(void);
s32 func_80094DF0(void);

s32 func_80094AB4(s32 arg0) {
    if (arg0 != 0) {
        return ((u32)func_80094E88() >> 24) & 1;
    }
    return func_80094DF0();
}
