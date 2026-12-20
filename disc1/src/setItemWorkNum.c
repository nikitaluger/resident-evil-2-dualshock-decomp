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
extern struct GStruct gGame;

void setItemWorkNum(register u32 no, register u32 num) {
    register struct GStruct *pG;
    u32 itemSize;

    pG = &gGame;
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
