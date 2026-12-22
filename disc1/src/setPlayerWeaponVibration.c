extern u8 gWeaponVibTable[];
extern u8 gWeaponVibrationTable[];
void padVibSet0(u8 arg0, s32 arg1);
void padVibSet1(u8 arg0, u8 arg1, s32 arg2);
void padVibFadeSet(u8 arg0, u8 arg1, u8 arg2, u8 arg3);

/**
 * Applies the vibration pattern of the player's current weapon: indexes the per-weapon vibration table
 * by (weapon id - 2) and programs the pad's two motors plus the fade parameters.
 */
void setPlayerWeaponVibration(u8 *pPlayer) {
    u32 rowOffset;
    s32 vibIndex;

    rowOffset = (u8)(*(u16 *)(pPlayer + 0x10E) - 2) * 6;
    padVibSet0(gWeaponVibTable[rowOffset], 0);
    vibIndex = *(u16 *)(pPlayer + 0x10E) - 2;
    padVibSet1(gWeaponVibTable[rowOffset + 1], gWeaponVibrationTable[vibIndex * 6], 0);
    padVibFadeSet(gWeaponVibTable[rowOffset + 5], gWeaponVibTable[rowOffset + 3], gWeaponVibTable[rowOffset + 4], gWeaponVibTable[rowOffset + 1]);
}
