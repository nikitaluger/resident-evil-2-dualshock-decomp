s32 espCall(s32, s16, s32, s16 *);
s32 Pl_weapon_vib(void *);
extern u8 D_800CFC00;
extern u16 Player_Cdir_y;

/**
 * Per-frame weapon ESP effect update. Every third animation step it spawns a muzzle-flash pair at the
 * weapon part's work matrix (depth chosen by D_800CFC00) and applies the weapon's controller
 * vibration; every sixth step it spawns an additional effect oriented by the player's facing angle.
 */
void updateWeaponEffects2(void *pWork) {
    s16 effectPos[3];
    register s32 pEffectBase;
    s32 pWeaponMtx;

    if ((*(u8 *)((s8 *)pWork + 0x14D) % 3) == 1) {
        pEffectBase = *(s32 *)((s8 *)pWork + 0x198) + 0x764;
        effectPos[0] = 0x46;
        effectPos[1] = 0x3E8;
        if ((u8) D_800CFC00 >= 4U) {
            effectPos[2] = -0x64;
        } else {
            effectPos[2] = -0x3C;
        }
        pWeaponMtx = pEffectBase + 0x48;
        espCall(0x01011000, 0, pWeaponMtx, effectPos);
        espCall(0x030C1000, 0, pWeaponMtx, effectPos);
        Pl_weapon_vib(pWork);
    }
    if ((*(u8 *)((s8 *)pWork + 0x14D) % 6) == 1) {
        s32 pParts = *(s32 *)((s8 *)pWork + 0x198);
        effectPos[0] = 0xAA;
        effectPos[1] = 0x118;
        effectPos[2] = 0x50;
        espCall(0x02010900, (s16)(Player_Cdir_y + 0x4B0), pParts + 0x7AC, effectPos);
    }
}
