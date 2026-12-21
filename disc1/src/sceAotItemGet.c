void setFlagBit(s32, u32);
s32 isEventFlagSet(s32, u32);
s32 mojiSetMessage(s32, s32, s32, s32);
s32 stageSoundEffect(s32, s32);
s32 findItemSlotById(u8);
s32 itemUseFrontFunc(void);

extern s32 gGame;
extern void *pSce_aot_on;
extern s32 gGameStatusFlags;
extern s32 gStopFlags;
extern s32 D_800CFDDC;
extern void *gEnemy1Ptr;
extern s8 gDoorDemoFlg;
extern u8 gMessItemId;

/**
 * Handles the player's action on an item object: reads the item flag byte (event-flag number plus a
 * valid bit), checks the inventory slot and shows the item-get message with the matching sound, or
 * opens the item-get screen when the item is not taken. Arms Front_func to finish transferring the
 * item and sets its event flag. Always returns 0.
 */
s32 sceAotItemGet(void *pItem) {
    u8 *pG;
    u8 *pDat;
    s32 slot;
    s32 messNo;
    u8 itemFlg;
    s32 itemId;

    pDat = pItem;
    pG = (u8 *) &gGame;
    if (D_800CFDDC != 0) {
        return 0;
    }
    if (((gGameStatusFlags & 0x90000000) == 0x90000000) && ((*(s32 *)gEnemy1Ptr & 1) != 0) && ((*(u16 *)((u8 *)gEnemy1Ptr + 0x21C) & 0x2000) != 0)) {
        messNo = 8;
        mojiSetMessage(0, 0x100, messNo, 0xFF000000);
        return 0;
    }
    itemFlg = pDat[0xF];
    if (itemFlg & 0x80) {
        if (isEventFlagSet((s32)(pG + 0x884C), itemFlg & 0x3F) == 0) {
            itemId = pDat[0x10];
            if (itemId == 0xFE) {
                mojiSetMessage(0, 0x100, 0xA, 0xFF000000);
                stageSoundEffect(0x02260000, 0);
                goto do_7730c;
            }
            if (itemId == 0xFF) {
                stageSoundEffect(0x02160000, 0);
                messNo = 0xB;
                mojiSetMessage(0, 0x100, messNo, 0xFF000000);
                return 0;
            }
            slot = findItemSlotById(itemId);
            if (slot >= 0) {
                gMessItemId = itemId;
                mojiSetMessage(0, 0x100, 5, 0xFF000000);
                stageSoundEffect(0x02250000, 0);
                *(void **)(pG + 0x82B0) = (void *) &itemUseFrontFunc;
                *(s8 *)(pG + 0x8061) = (s8)(slot + 1);
do_7730c:
                setFlagBit((s32)(pG + 0x884C), pDat[0xF] & 0x3F);
                return 0;
            }
            stageSoundEffect(0x02160000, 0);
            messNo = itemId - 0x4C;
            mojiSetMessage(0, 0x100, messNo, 0xFF000000);
            return 0;
        }
    }
    gDoorDemoFlg = 1;
    pSce_aot_on = pItem;
    gStopFlags |= 0xFF000000;
    return 0;
}
