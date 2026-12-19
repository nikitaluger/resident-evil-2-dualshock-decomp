/* identical to func_800872A8 (matched), with its names changed by decompdecomp */
u8 *func_8008BF3C(s32 arg0, u8 *arg1) {
    s32 var;
    s32 min;

    arg0 += 0x96;
    var = arg0 / 75;
    min = var / 60;
    arg1[2] = ((arg0 % 75) / 10) * 16 + (arg0 % 75) % 10;
    var %= 60;
    arg1[1] = (var / 10) * 16 + var % 10;
    arg1[0] = (min / 10) * 16 + min % 10;
    return arg1;
}
