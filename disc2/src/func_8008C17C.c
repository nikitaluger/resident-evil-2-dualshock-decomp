/* identical to func_8008C1C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8008C158 (matched), with its names changed by decompdecomp */
s32 func_8008A338(s32, s32, s32, s32);
s32 func_8008A87C(s32, s32);

s32 func_8008C17C(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = func_8008A338(arg0 & 0xFF, arg1, 0, 0);
    if (temp_v0_2 == 0) {
        return 0;
    }
    do {
        temp_v0 = func_8008A87C(temp_v0_2, arg2) & 0xFF;
    } while (temp_v0 == 0);
    return temp_v0 == 2;
}
