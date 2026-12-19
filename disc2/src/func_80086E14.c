/* identical to func_80086E5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80087EB8();

extern s32 D_800ACD20[];
extern s32 D_800ACDA8;
extern u8 D_800ACDB8;

s32 func_80086E14(u8 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 idx;
    s32 *base;
    s32 *p;
    s32 saved;
    s32 result;

    idx = arg0 & 0xFF;
    base = D_800ACD20;
    saved = D_800ACDA8;
    i = 3;
    p = &base[idx];
    result = 0;
    do {
        D_800ACDA8 = 0;
        if ((idx != 1) && (D_800ACDB8 & 0x10)) {
            func_80087EB8(1, 0, 0, 0);
        }
        if ((arg1 != 0) && (*p != 0) && (func_80087EB8(2, arg1, arg2, 0) != 0)) {
            goto retry;
        }
        D_800ACDA8 = saved;
        if (func_80087EB8(arg0 & 0xFF, arg1, arg2, 0) == 0) {
            goto done;
        }
    retry:
        ;
    } while (--i != -1);
    D_800ACDA8 = saved;
    result = -1;
done:
    return result + 1;
}
