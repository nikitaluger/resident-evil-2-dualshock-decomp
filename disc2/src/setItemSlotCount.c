/* identical to setItemSlotCount in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void setItemSlotCount(register u32 no, register u32 num) {
    register struct GStruct *pG;
    u32 itemSize;

    pG = &gGpuWork;
    itemSize = pG->Item_work[no].Size;
    if (itemSize == 0x01) {
        pG->Item_work[no + 1].Num = num;
        itemSize = pG->Item_work[no].Size;
    }
    if (itemSize == 0x02) {
        pG->Item_work[no - 1].Num = num;
    }
    pG->Item_work[no].Num = num;
}
