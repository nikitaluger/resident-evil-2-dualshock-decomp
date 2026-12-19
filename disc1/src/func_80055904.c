extern u8 *D_800CFE14[];
extern u8 gRoomObjects[];
extern u8 *D_800D4DD8[];

u32 func_80055904(u8 *pSce) {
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
        *(u8 **)(pSce + 0x154) = D_800CFE14[0];
        break;
    case 2:
        *(u8 **)(pSce + 0x154) = D_800CFE14[1];
        break;
    case 3:
        *(u8 **)(pSce + 0x154) = D_800CFE14[Idx + 2];
        break;
    case 4:
        *(u8 **)(pSce + 0x154) = gRoomObjects + Idx * 0x1F8;
        break;
    case 5:
        *(u8 **)(pSce + 0x154) = D_800D4DD8[Idx];
        break;
    }
    return 1;
}
