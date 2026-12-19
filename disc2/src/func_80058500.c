/* identical to func_80058528 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D5BB0;
extern u8 D_800D49F5[];

s32 func_80058500(void *arg0) {
    u8 *pData;
    u8 a1;
    u8 v1;
    u8 op;

    pData = *(u8 **)((u8 *)arg0 + 0x1C);
    a1 = 0;
    if ((D_800D5BB0 & 0x80) == 0) {
        a1 = D_800D49F5[D_800D5BB0 * 4];
    }
    *(u8 * volatile *)((u8 *)arg0 + 0x1C) = (u8 *)(*(u8 * volatile *)((u8 *)arg0 + 0x1C) + 3);
    op = pData[1];
    v1 = pData[2];
    switch (op) {
    case 0: return v1 == a1;
    case 1: return a1 > v1;
    case 2: return a1 >= v1;
    case 3: return a1 < v1;
    case 4: return a1 <= v1;
    case 5: return v1 != a1;
    case 6: return (v1 & a1) != 0;
    }
    return 1;
}
