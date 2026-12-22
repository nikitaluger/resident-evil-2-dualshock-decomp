/* identical to func_80045354 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 espCall(s32, s16, s32, s16 *);
s32 startPadVibration(void *);
extern u8 gSelectedOption;
extern u16 gPlayerCdirY;

/**
 * Per-frame weapon effect update: when the actor's animation frame is 1 mod 3 it spawns two ESP
 * effects at the weapon matrix with a muzzle hot spot and starts the pad vibration; when it is 1 mod 6
 * it spawns a third ESP effect whose direction follows the player's facing angle.
 */
void updateWeaponEffects2(void *pEm) {
    s16 hotSpot[3];
    register s32 effectOfs;
    s32 pEffectMat;

    if ((*(u8 *)((s8 *)pEm + 0x14D) % 3) == 1) {
        effectOfs = *(s32 *)((s8 *)pEm + 0x198) + 0x764;
        hotSpot[0] = 0x46;
        hotSpot[1] = 0x3E8;
        if ((u8) gSelectedOption >= 4U) {
            hotSpot[2] = -0x64;
        } else {
            hotSpot[2] = -0x3C;
        }
        pEffectMat = effectOfs + 0x48;
        espCall(0x01011000, 0, pEffectMat, hotSpot);
        espCall(0x030C1000, 0, pEffectMat, hotSpot);
        startPadVibration(pEm);
    }
    if ((*(u8 *)((s8 *)pEm + 0x14D) % 6) == 1) {
        s32 pParts = *(s32 *)((s8 *)pEm + 0x198);
        hotSpot[0] = 0xAA;
        hotSpot[1] = 0x118;
        hotSpot[2] = 0x50;
        espCall(0x02010900, (s16)(gPlayerCdirY + 0x4B0), pParts + 0x7AC, hotSpot);
    }
}
