extern char Item_info[];
extern char Item_mix_tbl[];
extern char Inventory[];
extern char gItemWork[];
extern u8 gEquipNo;
s32 findItemSlotById(s32 arg0);
void removeInventoryItem(void);
void setItemWorkNum(s32 arg0, s32 arg1);

/**
 * Uses the equipped item: reads its item data, finds the first item it is paired with, and moves up to
 * Item_max units from that item's stack into the equipped slot (clearing the stack when it holds no
 * more than Item_max). The equipped slot's work number is then refreshed with setItemWorkNum.
 */
void useEquippedItem(void) {
    s32 target;
    s32 itemDataOfs;
    s32 slotOfs;
    s32 availNum;
    u8 targetNum;
    s32 amount;

    itemDataOfs = *(Inventory + (gEquipNo * 4)) * 8;
    itemDataOfs = itemDataOfs;
    amount = *(Item_info + itemDataOfs);
    target = *(u8 *)(*(s32 *)(Item_mix_tbl + itemDataOfs));
    target = findItemSlotById(target) * 4;
    slotOfs = target;
    targetNum = *(gItemWork + slotOfs);
    availNum = targetNum & 0xFF;
    if ((u32) amount < (u32) availNum) {
        *(gItemWork + slotOfs) = targetNum - amount;
    } else {
        *(Inventory + slotOfs) = 0;
        amount = availNum;
        removeInventoryItem();
    }
    setItemWorkNum(gEquipNo, *(gItemWork + (gEquipNo * 4)) + amount);
}
