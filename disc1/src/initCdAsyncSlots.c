extern u8 gCdAsyncSlots[];
extern u8 gCdAsyncSlotDataPtr[];
extern u8 gCdAsyncSlotCallback[];
extern u8 gCdAsyncSlotBuf0[];
extern u8 gCdAsyncSlotBuf1[];
extern u8 gCdAsyncSlotBuf2[];
s32 func_80095844();

/**
 * Initializes the three CD async read slots: clears each slot status, links per-slot data and callback
 * pointers, seeds the data flag, and assigns the fixed CD read buffers.
 */
void initCdAsyncSlots(void) {
    s32 slot;
    s32 slotOffset;
    s32 dataOffset;
    s32 dataFlag;
    u8 *biosBase;
    u8 *slotData;

    biosBase = (u8 *)0x100;
    slot = 0;
    dataFlag = 0x404;
    dataOffset = 0xC0;
    slotOffset = 0;
    for (; slot < 3; slot++) {
        *(u16 *)(gCdAsyncSlots + slotOffset) = 0;
        slotData = (u8 *)(*(u32 *)(biosBase + 0x10) + dataOffset);
        dataOffset += 0xC0;
        *(u8 **)(gCdAsyncSlotDataPtr + slotOffset) = slotData;
        *(u32 *)(slotData + 0x94) = dataFlag;
        *(u8 **)(gCdAsyncSlotCallback + slotOffset) = (u8 *)func_80095844();
        slotOffset += 0x80;
    }
    *(u32 *)gCdAsyncSlotBuf0 = 0x801FFB00;
    *(u32 *)gCdAsyncSlotBuf1 = 0x801FF400;
    *(u32 *)gCdAsyncSlotBuf2 = 0x801FED00;
}
