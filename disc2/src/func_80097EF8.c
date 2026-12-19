/* identical to func_80097F40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u8 func_80097EF8(u8 *arg0) {
    s32 idx;
    u8 *ptr;
    u8 result;
    idx = arg0[0x45] - 3;
    switch (arg0[0x36]) {
    case 0:
        if (idx < 6) {
            if (*(arg0 + idx + 0x57) == 0) {
                return 0;
            }
        }
        if (idx < arg0[0x34]) {
            ptr = (u8 *)(*(s32 *)(arg0 + 0x28) + idx);
            goto load;
        }
        return 0;
    load:
        return *ptr;
    case 0x4D:
        if (idx < arg0[0x35]) {
            ptr = (u8 *)(*(s32 *)(arg0 + 0x2C) + idx);
            goto load;
        }
        return 0xFF;
    default:
        if (idx < arg0[0x35]) {
            result = *(u8 *)(*(s32 *)(arg0 + 0x2C) + idx);
        } else {
            result = 0;
        }
        return result;
    }
}
