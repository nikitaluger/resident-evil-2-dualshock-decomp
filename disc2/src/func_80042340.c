/* identical to func_80042368 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800A6D84[];
extern s16 D_800A6D8C[];
extern s16 D_800A6D8E[];
extern s16 D_800A6DF0;
extern s8 D_800A6E24[];

void func_80042340(void *arg0, s32 arg1, s16 arg2) {
    s32 t0 = ((u8 *)arg0)[8];
    s32 a1;
    s32 v1;
    s32 tmp;
    s32 idx;
    s16 *base;

    ((u32 *)arg0)[0] &= 0x1FFFFFFF;
    base = (s16 *)((u8 *)D_800A6D84 + (arg2 + (arg2 * 7)));
    a1 = ((s32 *)arg0)[0xF];
    v1 = *(s16 *)((u8 *)base + D_800A6E24[t0] * 2 + 4) + a1;
    if ((arg2 == 0xD) && (t0 == 0xE)) {
        v1 = D_800A6DF0 + a1;
    }
    tmp = v1 * (((s16 *)arg0)[0xEF]);
    tmp >>= 0xC;
    idx = ((arg2 << 16) >> 13) - 8;
    if (arg1 < (tmp + *(s16 *)((u8 *)D_800A6D8C + idx))) {
        ((u32 *)arg0)[0] |= 0x80000000;
    } else if (arg1 > (tmp + *(s16 *)((u8 *)D_800A6D8E + idx))) {
        ((u32 *)arg0)[0] |= 0x20000000;
    } else {
        ((u32 *)arg0)[0] |= 0x40000000;
    }
}
