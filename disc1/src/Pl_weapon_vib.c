extern u8 D_800A6ED0[];
extern u8 D_800A6ED2[];
void padVibSet0(u8 arg0, s32 arg1);
void padVibSet1(u8 arg0, u8 arg1, s32 arg2);
void padVibFadeSet(u8 arg0, u8 arg1, u8 arg2, u8 arg3);

void Pl_weapon_vib(u8 *pEm) {
    u32 row;
    s32 temp_v1;

    row = (u8)(*(u16 *)(pEm + 0x10E) - 2) * 6;
    padVibSet0(D_800A6ED0[row], 0);
    temp_v1 = *(u16 *)(pEm + 0x10E) - 2;
    padVibSet1(D_800A6ED0[row + 1], D_800A6ED2[temp_v1 * 6], 0);
    padVibFadeSet(D_800A6ED0[row + 5], D_800A6ED0[row + 3], D_800A6ED0[row + 4], D_800A6ED0[row + 1]);
}
