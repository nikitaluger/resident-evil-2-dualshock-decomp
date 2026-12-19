/* identical to func_8008FC1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008FBD4(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 __rise;
    s8 var_a0;

    var_a0 = 5;
    if ((*(s16 *)(arg1 + 4) == 0) || (*(s16 *)(arg1 + 6) == 0)) {
        var_a0 = 0;
    }
    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s32 *)(arg0 + 8) = 0x80000000;
    *(s8 *)(arg0 + 3) = var_a0;
    __rise = *(s32 *)arg1;
    *(s32 *)(arg0 + 0x10) = (arg3 << 0x10) | (arg2 & 0xFFFF);
    *(s32 *)(arg0 + 0xC) = __rise;
    *(s32 *)(arg0 + 0x14) = *(s32 *)(arg1 + 4);
}
