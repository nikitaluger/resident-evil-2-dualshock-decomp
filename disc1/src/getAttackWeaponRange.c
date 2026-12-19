typedef struct {
    u8 pad0[8];
    s16 Jyo_ue;
    s16 Jyo_ge;
    s16 Tyu_ue;
    s16 Tyu_ge;
    s16 Ge_ue;
    s16 Ge_ge;
} ATTACK_WEAPON_EM;

/**
 * Selects the weapon hit zone from the lowest set bit of modeFlags (0-2 low, 3 middle, 4-6 high) and
 * returns one third of that zone's vertical span. Writes the resulting upper and lower Y bounds to
 * pMaxY and pMinY.
 */
s32 getAttackWeaponRange(ATTACK_WEAPON_EM *pWeapon, u8 modeFlags, s32 *pMaxY, s32 *pMinY) {
    u32 zone;
    s32 step;

    zone = 0;
    while (!(modeFlags & 1)) {
        modeFlags >>= 1;
        zone++;
    }
    switch (zone) {
    case 0:
        step = (pWeapon->Ge_ue - pWeapon->Ge_ge) / 3;
        *pMaxY = pWeapon->Ge_ue - step * 2;
        *pMinY = pWeapon->Ge_ge - step * 2;
        break;
    case 1:
        step = (pWeapon->Ge_ue - pWeapon->Ge_ge) / 3;
        *pMaxY = pWeapon->Ge_ue - step;
        *pMinY = pWeapon->Ge_ge - step;
        break;
    case 2:
        step = (pWeapon->Ge_ue - pWeapon->Ge_ge) / 3;
        *pMaxY = pWeapon->Ge_ue;
        *pMinY = pWeapon->Ge_ge;
        break;
    case 3:
        step = (pWeapon->Tyu_ue - pWeapon->Tyu_ge) / 3;
        *pMaxY = pWeapon->Tyu_ue;
        *pMinY = pWeapon->Tyu_ge;
        break;
    case 4:
        step = (pWeapon->Jyo_ue - pWeapon->Jyo_ge) / 3;
        *pMaxY = pWeapon->Jyo_ue;
        *pMinY = pWeapon->Jyo_ge;
        break;
    case 5:
        step = (pWeapon->Jyo_ue - pWeapon->Jyo_ge) / 3;
        *pMaxY = pWeapon->Jyo_ue + step;
        *pMinY = pWeapon->Jyo_ge + step;
        break;
    case 6:
        step = (pWeapon->Jyo_ue - pWeapon->Jyo_ge) / 3;
        *pMaxY = pWeapon->Jyo_ue + step * 2;
        *pMinY = pWeapon->Jyo_ge + step * 2;
        break;
    }
    return step;
}
