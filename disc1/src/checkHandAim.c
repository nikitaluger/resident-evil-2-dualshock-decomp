extern s16 gHandAimWeaponTable[];
extern s16 gHandAimMinY[];
extern s16 gHandAimMaxY[];
extern s16 gHandAimSpecialOffset;
extern s8 gHandAimIdIndex[];

/**
 * Checks a player hand/weapon Y position against weapon-specific aim thresholds and sets the
 * aim-height flags in Be_flg (too low, in range, or too high). Used by player weapon routines to
 * select the aiming animation/state.
 */
void checkHandAim(void *pEm, s32 handY, s16 weaponType) {
    s32 charaId = ((u8 *)pEm)[8];
    s32 posY;
    s32 aimOffset;
    s32 scaledOffset;
    s32 tableIndex;
    s16 *weaponEntry;

    ((u32 *)pEm)[0] &= 0x1FFFFFFF;
    weaponEntry = (s16 *)((u8 *)gHandAimWeaponTable + (weaponType + (weaponType * 7)));
    posY = ((s32 *)pEm)[0xF];
    aimOffset = *(s16 *)((u8 *)weaponEntry + gHandAimIdIndex[charaId] * 2 + 4) + posY;
    if ((weaponType == 0xD) && (charaId == 0xE)) {
        aimOffset = gHandAimSpecialOffset + posY;
    }
    scaledOffset = aimOffset * (((s16 *)pEm)[0xEF]);
    scaledOffset >>= 0xC;
    tableIndex = ((weaponType << 16) >> 13) - 8;
    if (handY < (scaledOffset + *(s16 *)((u8 *)gHandAimMinY + tableIndex))) {
        ((u32 *)pEm)[0] |= 0x80000000;
    } else if (handY > (scaledOffset + *(s16 *)((u8 *)gHandAimMaxY + tableIndex))) {
        ((u32 *)pEm)[0] |= 0x20000000;
    } else {
        ((u32 *)pEm)[0] |= 0x40000000;
    }
}
