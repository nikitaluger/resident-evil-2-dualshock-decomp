void *memcpy(void *dst, void *src, u32 n);
extern u8 plMotionOfsTbl[];
extern u8 attackWeaponTbl[];
extern u8 gunJtgIndex[];
extern u8 espSlotFlg[];

void initWeaponAttr(void *arg0, void *arg1);
s32 espCall(s32 arg0, s32 arg1, void *arg2, void *arg3);
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 Weapon_at_ck(void *arg0, s32 arg1, void *arg2);
void checkHandAim(void *arg0, s32 arg1, s16 arg2);
void Pl_water(void *arg0);

/**
 * Per-frame player gun action: seeds the attack motion and ESP effect once per
 * shot, tests the attack against enemies (setting the hit flag), and advances
 * the motion sequence.
 */
void playerGunAction(void *arg0, s32 arg1, s32 arg2) {
    s16 motionOfs[8];
    s16 espSvec[3];
    s16 waterY;
    s32 hitFlg;
    u32 gunNo;
    u8 savedFlg;
    void *pMat;

    typedef struct { s16 f[5]; } S10;
    *(S10 *)motionOfs = *(S10 *)plMotionOfsTbl;
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        savedFlg = *(u8 *)((u8 *)arg0 + 8);
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x14C) = (s32)(motionOfs[(u16)*(u16 *)((u8 *)arg0 + 0x154) >> 0xD] + 0x70000);
        *(u8 *)((u8 *)arg0 + 8) = 1;
        checkHandAim(arg0, *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x198) + 0x9C8), 3);
        *(u8 *)((u8 *)arg0 + 8) = savedFlg;
        initWeaponAttr(arg0, (u8 *)attackWeaponTbl + (gunJtgIndex[(u32)*(u32 *)((u8 *)arg0 + 0) >> 0x1D] * 8));
        *(u16 *)((u8 *)arg0 + 0x21C) &= 0xBFFF;
        waterY = *(s16 *)((u8 *)arg0 + 0x10C);
        if (waterY != 0) {
            if (waterY < *(s16 *)((u8 *)arg0 + 0x1C2)) {
                Pl_water(arg0);
            }
        }
        pMat = (u8 *)*(void **)((u8 *)arg0 + 0x198) + 0x7AC;
        espSvec[0] = 0x8A;
        espSvec[1] = 0x267;
        espSvec[2] = 8;
        espCall(0x030A0E00, 0, pMat, &espSvec);
        *(espSlotFlg + ((espCall(0x01000E00, 0, pMat, &espSvec) & 0xFF) * 0x7C)) = 1;
    }
    gunNo = (u32)*(u32 *)((u8 *)arg0 + 0) >> 0x1D;
    hitFlg = Weapon_at_ck(arg0, gunNo | 0x20000, (u8 *)attackWeaponTbl + (gunJtgIndex[gunNo] * 8));
    if (hitFlg != 0) {
        if (hitFlg != 0xFF) {
            *(u16 *)((u8 *)arg0 + 0x21C) |= 0x4000;
        }
    }
    if (updateMotionSequence((u8 *)arg0, (u32)arg1, (u32)arg2, 0x200) != 0) {
        *(s16 *)((u8 *)arg0 + 6) = 1;
    }
}
