/* identical to func_8008F690 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_8008F628 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 func_8008F7E0(s32 arg0, s32 arg1);
s32 func_8009061C(s16 *arg0, s32 arg1);

s32 func_8008F648(s32 arg0, s32 arg1, s32 arg2) {
    s16 sp10[4];

    sp10[2] = 16;
    sp10[0] = arg1;
    sp10[1] = arg2;
    sp10[3] = 1;
    func_8009061C(sp10, arg0);
    return func_8008F7E0(arg1, arg2) & 0xFFFF;
}
