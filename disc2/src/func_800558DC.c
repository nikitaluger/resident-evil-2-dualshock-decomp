/* identical to func_80055904 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800CFDCC[];
extern u8 D_800D02DC[];
extern u8 *D_800D4D90[];

u32 func_800558DC(u8 *pSce) {
    u8 Kind;
    u8 *pData;
    s32 Idx;

    pData = *(u8 **)(pSce + 0x1C);
    *(u32 *)(pSce + 0x158) = 0;
    *(u32 *)(pSce + 0x15C) = 0;
    *(u32 *)(pSce + 0x160) = 0;
    *(u32 *)(pSce + 0x164) = 0;
    *(u32 *)(pSce + 0x168) = 0;
    *(u32 *)(pSce + 0x16C) = 0;
    Kind = pData[1];
    Idx = *(s8 *)(pData + 2);
    *(u8 **)(pSce + 0x1C) = pData + 3;
    switch (Kind) {
    case 1:
        *(u8 **)(pSce + 0x154) = D_800CFDCC[0];
        break;
    case 2:
        *(u8 **)(pSce + 0x154) = D_800CFDCC[1];
        break;
    case 3:
        *(u8 **)(pSce + 0x154) = D_800CFDCC[Idx + 2];
        break;
    case 4:
        *(u8 **)(pSce + 0x154) = D_800D02DC + Idx * 0x1F8;
        break;
    case 5:
        *(u8 **)(pSce + 0x154) = D_800D4D90[Idx];
        break;
    }
    return 1;
}
