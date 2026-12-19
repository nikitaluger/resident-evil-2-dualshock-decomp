extern s16 D_800A6DC8[];
extern s16 D_800A6DD0[];
extern s16 D_800A6DD2[];
extern s16 D_800A6E34;
extern s8 D_800A6E68[];

void Hand_ck(void *arg0, s32 arg1, s16 arg2) {
    s32 t0 = ((u8 *)arg0)[8];
    s32 a1;
    s32 v1;
    s32 tmp;
    s32 idx;
    s16 *base;

    ((u32 *)arg0)[0] &= 0x1FFFFFFF;
    base = (s16 *)((u8 *)D_800A6DC8 + (arg2 + (arg2 * 7)));
    a1 = ((s32 *)arg0)[0xF];
    v1 = *(s16 *)((u8 *)base + D_800A6E68[t0] * 2 + 4) + a1;
    if ((arg2 == 0xD) && (t0 == 0xE)) {
        v1 = D_800A6E34 + a1;
    }
    tmp = v1 * (((s16 *)arg0)[0xEF]);
    tmp >>= 0xC;
    idx = ((arg2 << 16) >> 13) - 8;
    if (arg1 < (tmp + *(s16 *)((u8 *)D_800A6DD0 + idx))) {
        ((u32 *)arg0)[0] |= 0x80000000;
    } else if (arg1 > (tmp + *(s16 *)((u8 *)D_800A6DD2 + idx))) {
        ((u32 *)arg0)[0] |= 0x20000000;
    } else {
        ((u32 *)arg0)[0] |= 0x40000000;
    }
}
