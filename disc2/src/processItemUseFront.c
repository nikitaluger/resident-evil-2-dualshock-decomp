/* identical to func_80051718 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCurItemSlot;
extern u8 gGpuWork[];
extern s32 gSystemFlags;
extern u8 gItemUseDelay;
extern s32 gItemUsePending;
extern u8 gItemUseFlags;

void startMessage(s32, s32, s32, s32);
void compactInventoryItems(void);

/* Front-end of item use: countdowns the item-use delay, decrements the equipped item's Num, compacts inventory when done, shows the use-up message and sets system flags. */ void processItemUseFront(void) {
    s32 delayLeft;
    u8 newNum;
    u8 *gameWork = gGpuWork;
    u8 *itemRec;

    if (gItemUseDelay == 0) {
        if (!(gItemUseFlags & 0x80)) {
            if (!(gItemUseFlags & 1)) {
                *(s8 *)(gameWork + gCurItemSlot * 4 + 0x8854) = 0;
                *(s8 *)(gameWork + gCurItemSlot * 4 + 0x8856) = 0;
                compactInventoryItems();
            } else {
                *(s8 *)(gameWork + gCurItemSlot * 4 + 0x8855) = 1;
            }
            *(s32 *)(gameWork + 0x82B0) = 0;
        }
    } else {
        delayLeft = gItemUseDelay - 1;
        gCurItemSlot = delayLeft;
        if (!(gItemUseFlags & 0x80)) {
            itemRec = gameWork + delayLeft * 4;
            newNum = *(u8 *)(itemRec + 0x8855) - 1;
            *(u8 *)(itemRec + 0x8855) = newNum;
            if (!(newNum & 0xFF)) {
                startMessage(0, 0x100, 9, 0xFF000000);
                gSystemFlags |= 0xFF000000;
            } else {
                gItemUsePending = 0;
            }
            *(s8 *)(gameWork + 0x8061) = 0;
        }
    }
}
