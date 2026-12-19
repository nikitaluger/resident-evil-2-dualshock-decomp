/* identical to func_8004FA28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8004FA00(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3) {
    s32 result;
    s32 var_a1;
    s32 mode;

    mode = (*(u16 *)(arg3 + 0xA) & 0x30) >> 4;
    switch (mode) {
    case 0:
        result = ((*(s16 *)arg3 + *(u16 *)(arg3 + 4) - *(s32 *)arg0) / 540) * 450;
        break;
    case 1:
        result = (*(s32 *)arg0 - *(s16 *)arg3) / 540 * 450;
        break;
    case 2:
        result = ((*(s16 *)(arg3 + 2) + *(u16 *)(arg3 + 6) - *(s32 *)(arg0 + 8)) / 540) * 450;
        break;
    case 3:
        result = (*(s32 *)(arg0 + 8) - *(s16 *)(arg3 + 2)) / 540 * 450;
        break;
    }
    var_a1 = arg1 - arg2;
    if (var_a1 < result) {
        result = var_a1;
    }
    if (result < 0) {
        result = 0;
    }
    return result;
}
