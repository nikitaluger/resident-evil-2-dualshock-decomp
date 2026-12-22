extern u8 gMessItemId;
extern u8 gItemGet;
extern s32 gAotRecordPtr;
extern s32 pCAot;
extern s32 gSystemFlg;
extern s32 gGameStatusFlags;
extern s32 gStopFlags;
extern s8 D_800CFBFD;
extern s8 D_800CFBFE;
extern s8 St_type;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;

/**
 * AOT jump-table handler (Id 2) for taking an item: copies the item id from the AOT item data into
 * gItemGet/gMessItemId, saves the current AOT record in gAotRecordPtr, and forces a count of 2 for item
 * 0x1E when system flag 0x40 is set. If the item's action byte has bit 0 set it sets the pickup state
 * (D_800CFBFD/D_800CFBFE) and returns 1; otherwise it arms the status-screen item-get sequence
 * (St_type 2, status flag 0x8000, stop flags backed up) and returns 0.
 */
u32 aotItemGetStart(u8 *pItemData) {
    gItemGet = gMessItemId = *pItemData;
    gAotRecordPtr = pCAot;
    if ((gSystemFlg & 0x40) != 0 && gMessItemId == 0x1E) {
        *(s16 *)(pItemData + 2) = 2;
    }
    if ((pItemData[7] & 1) != 0) {
        D_800CFBFD = 6;
        D_800CFBFE = 0;
        return 1;
    }
    St_type = 2;
    gDoorDemoFlg = 1;
    gStopFlagsBak = gStopFlags;
    gGameStatusFlags |= 0x8000;
    return 0;
}
