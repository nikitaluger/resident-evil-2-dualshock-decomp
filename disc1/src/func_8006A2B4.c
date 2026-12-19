extern char D_800A9E1C[];
extern char D_800A9E20[];
extern char D_800D4A3C[];
extern char D_800D4A3D[];
extern u8 D_800D5BF8;
s32 findItemSlotById(s32 arg0);
void removeInventoryItem(void);
void func_800694B8(s32 arg0, s32 arg1);

void func_8006A2B4(void) {
    s32 temp;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_a0;
    u8 temp_a1;
    s32 var_s0;

    temp_v0 = *(D_800D4A3C + (D_800D5BF8 * 4)) * 8;
    temp_v0 = temp_v0;
    var_s0 = *(D_800A9E1C + temp_v0);
    temp = *(u8 *)(*(s32 *)(D_800A9E20 + temp_v0));
    temp = findItemSlotById(temp) * 4;
    temp_v1 = temp;
    temp_a1 = *(D_800D4A3D + temp_v1);
    temp_a0 = temp_a1 & 0xFF;
    if ((u32) var_s0 < (u32) temp_a0) {
        *(D_800D4A3D + temp_v1) = temp_a1 - var_s0;
    } else {
        *(D_800D4A3C + temp_v1) = 0;
        var_s0 = temp_a0;
        removeInventoryItem();
    }
    func_800694B8(D_800D5BF8, *(D_800D4A3D + (D_800D5BF8 * 4)) + var_s0);
}
