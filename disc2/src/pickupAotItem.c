/* identical to func_80051884 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_mojiMessItem;
extern u8 gCurPickedItem;
extern s32 g_pAotData;
extern s32 gCurSceAot;
extern s32 gSysFlag;
extern s32 gGameStatusFlag;
extern s32 gSysFlags;
extern s8 gItemEventState;
extern s8 gItemEventSubState;
extern s8 gDoorDemoType;
extern s8 gDoorDemoFlag;
extern s32 gSavedSystemFlags;

/* Picks up an item in an AOT scene trigger: echoes the item id to gCurPickedItem, records the current AOT data, sets door-demo fields when the sys flag and item id match, and either returns 1 when the item flag bit is set (setting item event state/sub-state) or returns 0 after marking door-demo active, saving system flags and setting the status flag. */ u32 pickupAotItem(u8 *item) {
    gCurPickedItem = g_mojiMessItem = *item;
    g_pAotData = gCurSceAot;
    if ((gSysFlag & 0x40) != 0 && g_mojiMessItem == 0x1E) {
        *(s16 *)(item + 2) = 2;
    }
    if ((item[7] & 1) != 0) {
        gItemEventState = 6;
        gItemEventSubState = 0;
        return 1;
    }
    gDoorDemoType = 2;
    gDoorDemoFlag = 1;
    gSavedSystemFlags = gSysFlags;
    gGameStatusFlag |= 0x8000;
    return 0;
}
