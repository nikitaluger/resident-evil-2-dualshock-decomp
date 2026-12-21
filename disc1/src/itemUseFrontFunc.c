extern s32 gItemSlotNo;
extern u8 gGame[];
extern s32 gStopFlags;
extern u8 gFrontFuncRtn;
extern s32 gFrontFunc;
extern u8 gMessageFlags;

void mojiSetMessage(s32, s32, s32, s32);
void removeInventoryItem(void);

/**
 * Front function for the inventory item action: once the message is gone it either removes the current
 * item or resets its count, or consumes one unit from the pending slot (showing the used-up message
 * and stopping the game when none remain), then clears the front-function state.
 */
void itemUseFrontFunc(void) {
    s32 slot;
    u8 count;
    u8 *pG = gGame;
    u8 *pItem;

    if (gFrontFuncRtn == 0) {
        if (!(gMessageFlags & 0x80)) {
            if (!(gMessageFlags & 1)) {
                *(s8 *)(pG + gItemSlotNo * 4 + 0x8854) = 0;
                *(s8 *)(pG + gItemSlotNo * 4 + 0x8856) = 0;
                removeInventoryItem();
            } else {
                *(s8 *)(pG + gItemSlotNo * 4 + 0x8855) = 1;
            }
            *(s32 *)(pG + 0x82B0) = 0;
        }
    } else {
        slot = gFrontFuncRtn - 1;
        gItemSlotNo = slot;
        if (!(gMessageFlags & 0x80)) {
            pItem = pG + slot * 4;
            count = *(u8 *)(pItem + 0x8855) - 1;
            *(u8 *)(pItem + 0x8855) = count;
            if (!(count & 0xFF)) {
                mojiSetMessage(0, 0x100, 9, 0xFF000000);
                gStopFlags |= 0xFF000000;
            } else {
                gFrontFunc = 0;
            }
            *(s8 *)(pG + 0x8061) = 0;
        }
    }
}
