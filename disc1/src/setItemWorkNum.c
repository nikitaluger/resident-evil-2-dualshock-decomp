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

/* Sets the quantity of an item slot; when the item's Size field is 1 it also sets the next slot's quantity, when Size is 2 it sets the previous slot's quantity, then always sets the requested slot's quantity. Used by item use and decrease routines. */ void setItemWorkNum(register u32 itemNo, register u32 count) {
    register struct GStruct *game;
    u32 itemSize;

    game = &gGame;
    itemSize = game->Item_work[itemNo].Size;
    if (itemSize == 0x01) {
        game->Item_work[itemNo + 1].Num = count;
        itemSize = game->Item_work[itemNo].Size;
    }
    if (itemSize == 0x02) {
        game->Item_work[itemNo - 1].Num = count;
    }
    game->Item_work[itemNo].Num = count;
}
