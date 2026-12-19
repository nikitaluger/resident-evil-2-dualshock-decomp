/* identical to func_801C3BC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_800957CC(u8 *arg0);

s32 func_801C3BC8(s32 arg0) {
    u8 buf[6] = "bu00:";

    buf[2] += arg0;
    return func_800957CC(buf) ^ 1;
}
