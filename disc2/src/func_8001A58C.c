/* identical to func_8001A58C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001A58C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    if (arg0 < arg1) {
        return 0;
    }
    if (arg0 < arg2) {
        return 1;
    }
    if (arg0 < arg3) {
        return 2;
    }
    return 3;
}
