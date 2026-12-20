extern char Item_info[];
extern char D_800A9E20[];
extern char Inventory[];
extern char gItemWork[];
extern u8 gEquipNo;
s32 findItemSlotById(s32 arg0);
void removeInventoryItem(void);
void setItemWorkNum(s32 arg0, s32 arg1);

void useEquippedItem(void) {
    s32 temp;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_a0;
    u8 temp_a1;
    s32 var_s0;

    temp_v0 = *(Inventory + (gEquipNo * 4)) * 8;
    temp_v0 = temp_v0;
    var_s0 = *(Item_info + temp_v0);
    temp = *(u8 *)(*(s32 *)(D_800A9E20 + temp_v0));
    temp = findItemSlotById(temp) * 4;
    temp_v1 = temp;
    temp_a1 = *(gItemWork + temp_v1);
    temp_a0 = temp_a1 & 0xFF;
    if ((u32) var_s0 < (u32) temp_a0) {
        *(gItemWork + temp_v1) = temp_a1 - var_s0;
    } else {
        *(Inventory + temp_v1) = 0;
        var_s0 = temp_a0;
        removeInventoryItem();
    }
    setItemWorkNum(gEquipNo, *(gItemWork + (gEquipNo * 4)) + var_s0);
}
