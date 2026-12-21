/* identical to func_80055904 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gMotionWork[];
extern u8 gObjectModelWork[];
extern u8 *g_pDoorWork[];

/**
 * Selects an SCE work/source pointer (player/enemy motion, object model, or door work) from script
 * data by kind and index, clears the following work fields, and advances the script cursor.
 */
u32 setupSceWorkSource(u8 *pSce) {
    u8 kind;
    u8 *pData;
    s32 index;

    pData = *(u8 **)(pSce + 0x1C);
    *(u32 *)(pSce + 0x158) = 0;
    *(u32 *)(pSce + 0x15C) = 0;
    *(u32 *)(pSce + 0x160) = 0;
    *(u32 *)(pSce + 0x164) = 0;
    *(u32 *)(pSce + 0x168) = 0;
    *(u32 *)(pSce + 0x16C) = 0;
    kind = pData[1];
    index = *(s8 *)(pData + 2);
    *(u8 **)(pSce + 0x1C) = pData + 3;
    switch (kind) {
    case 1:
        *(u8 **)(pSce + 0x154) = gMotionWork[0];
        break;
    case 2:
        *(u8 **)(pSce + 0x154) = gMotionWork[1];
        break;
    case 3:
        *(u8 **)(pSce + 0x154) = gMotionWork[index + 2];
        break;
    case 4:
        *(u8 **)(pSce + 0x154) = gObjectModelWork + index * 0x1F8;
        break;
    case 5:
        *(u8 **)(pSce + 0x154) = g_pDoorWork[index];
        break;
    }
    return 1;
}
