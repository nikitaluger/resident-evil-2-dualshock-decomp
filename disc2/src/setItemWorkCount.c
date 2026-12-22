/* identical to setItemWorkCount in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct ITEM_WORK {
    u8 Id;
    s8 Num;
    u8 Size;
    u8 pad;
};
struct GStruct {
    u8 pad[0x8854];
    struct ITEM_WORK Item_work[64];
};
extern struct GStruct gGpuWork;

/* Sets the item count in one item slot, carrying over the pair when the slot is a two-slot item */ void setItemWorkCount(register u32 slot, register u32 count) {
    register struct GStruct *pGpuWork;
    u32 itemSize;

    pGpuWork = &gGpuWork;
    itemSize = pGpuWork->Item_work[slot].Size;
    if (itemSize == 0x01) {
        pGpuWork->Item_work[slot + 1].Num = count;
        itemSize = pGpuWork->Item_work[slot].Size;
    }
    if (itemSize == 0x02) {
        pGpuWork->Item_work[slot - 1].Num = count;
    }
    pGpuWork->Item_work[slot].Num = count;
}
