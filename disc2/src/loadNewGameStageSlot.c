/* identical to func_80193FB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gWorkAllocPtr;
extern u8 gStageSlotIndex;
extern u8 gStageSlotBuf[];
extern u8 func_8019009C;
void cdReadSectors(s32, u8 *, s32, u8 *);
s32 copyWords16(u8 *, u8 *, s32);

/**
 * New-game init: reads CD file 0xA8 into the stage-load buffer and copies the
 * selected stage slot into the stage slot buffer used by the room loader.
 */
void loadNewGameStageSlot(void) {
    u8 *buf;

    buf = (u8 *)0x8018D270;
    gWorkAllocPtr = 0x8011A000;
    cdReadSectors(0xA8, buf, 0, &func_8019009C + 0x2C);
    copyWords16(gStageSlotBuf, buf + (gStageSlotIndex * 0x798), 0x798);
}
