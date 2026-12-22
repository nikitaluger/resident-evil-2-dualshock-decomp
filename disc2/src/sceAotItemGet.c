/* identical to func_80051514 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void setBitFlag(s32, u32);
s32 checkBitFlag(s32, u32);
s32 startMessage(s32, s32, s32, s32);
s32 soundEffect(s32, s32);
s32 findItemSlotById(u8);
s32 processItemUseFront(void);

extern s32 gGpuWork;
extern void *gDoorWorkPtr;
extern s32 gGameStatusFlag;
extern s32 gSysFlags;
extern s32 D_800CFD94;
extern void *g_pEnemy;
extern s8 gDoorDemoFlag;
extern u8 g_mojiMessItem;

/**
 * Handles an AOT item/key interaction: when the entry is gated (bit 0x80) and its saved flag is still
 * clear, it resolves the item id against the inventory, shows the matching message and sound, arms
 * processItemUseFront for the inventory update, and sets the flag. Otherwise it starts the door demo by
 * saving the work pointer and raising the system flags. Always returns 0.
 */
s32 sceAotItemGet(void *work) {
    u8 *gameWork;
    u8 *data;
    s32 itemSlot;
    s32 msgNo;
    u8 lockFlags;
    s32 itemId;

    data = work;
    gameWork = (u8 *) &gGpuWork;
    if (D_800CFD94 != 0) {
        return 0;
    }
    if (((gGameStatusFlag & 0x90000000) == 0x90000000) && ((*(s32 *)g_pEnemy & 1) != 0) && ((*(u16 *)((u8 *)g_pEnemy + 0x21C) & 0x2000) != 0)) {
        msgNo = 8;
        startMessage(0, 0x100, msgNo, 0xFF000000);
        return 0;
    }
    lockFlags = data[0xF];
    if (lockFlags & 0x80) {
        if (checkBitFlag((s32)(gameWork + 0x884C), lockFlags & 0x3F) == 0) {
            itemId = data[0x10];
            if (itemId == 0xFE) {
                startMessage(0, 0x100, 0xA, 0xFF000000);
                soundEffect(0x02260000, 0);
                goto do_7730c;
            }
            if (itemId == 0xFF) {
                soundEffect(0x02160000, 0);
                msgNo = 0xB;
                startMessage(0, 0x100, msgNo, 0xFF000000);
                return 0;
            }
            itemSlot = findItemSlotById(itemId);
            if (itemSlot >= 0) {
                g_mojiMessItem = itemId;
                startMessage(0, 0x100, 5, 0xFF000000);
                soundEffect(0x02250000, 0);
                *(void **)(gameWork + 0x82B0) = (void *) &processItemUseFront;
                *(s8 *)(gameWork + 0x8061) = (s8)(itemSlot + 1);
do_7730c:
                setBitFlag((s32)(gameWork + 0x884C), data[0xF] & 0x3F);
                return 0;
            }
            soundEffect(0x02160000, 0);
            msgNo = itemId - 0x4C;
            startMessage(0, 0x100, msgNo, 0xFF000000);
            return 0;
        }
    }
    gDoorDemoFlag = 1;
    gDoorWorkPtr = work;
    gSysFlags |= 0xFF000000;
    return 0;
}
