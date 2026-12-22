typedef struct {
    u8 pad000[6];
    u16 routine23;          /* 0x06: Routine_2/Routine_3 as one halfword */
    u8 pad008[0x30];        /* 0x08 */
    u8 pos[0x3E];           /* 0x38: 3D sound position passed to stageSoundEffect */
    u16 dirY;               /* 0x76: facing angle, turned by the left/right input */
    u8 pad078[0x94];        /* 0x78 */
    s16 water;              /* 0x10C: water surface height under the player */
    u16 weaponType;         /* 0x10E: equipped weapon id (low 12 bits) */
    u8 pad110[0x34];        /* 0x110 */
    u16 spdXLo;             /* 0x144: low half of Spd_x */
    u8 pad146[6];           /* 0x146 */
    s32 move;               /* 0x14C: Move_no/Move_cnt/Hokan_flg/Mplay_flg */
    u8 pad150[4];           /* 0x150 */
    u16 statusFlg;          /* 0x154: player status flags */
    u8 pad156[0x6C];        /* 0x156 */
    s16 ground;             /* 0x1C2: ground height under the player */
} PlayerWork;

extern u32 pl_mv05_t2_init[];
extern u32 pl_mv05_t2_spr[];
extern u8 gunJtgIndex[];
extern u8 gWeaponVibrationTable[];
extern u8 Pl_weapon_tbl[];
extern s32 gKeyTrigger;

void initWeaponAttr(void *, void *);
void setWeaponPartTimer(void *);
void Weapon_at_ck(void *, s32, void *);
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 stageSoundEffect(u32 arg0, void *arg1);
void padVibFadeSet(int arg0, int arg1, int arg2, int arg3);
s32 checkEquippedItemUsable(u32 arg0);
s32 hasMixItemInInventory(void);
void Pl_water(void *arg0);

/**
 * Per-frame update of the player's weapon-attack motion. It starts the attack
 * (motion, weapon sound, hit-box set-up), advances the motion, runs the weapon
 * hit check while the attack is active, handles fire/cancel input, and turns
 * the player left or right.
 */
void updatePlayerWeaponMotion(PlayerWork *pEm, u32 motionParam1, u32 motionParam2, s32 inputFlags) {
    u8 jtg;

    jtg = 2;
    switch (((u8 *)pEm)[7]) {
    case 0:
        pEm->move = 0x7000A;
        pEm->statusFlg |= 0x4000;
        ((void (*)(void *))pl_mv05_t2_init[pEm->weaponType & 0xFFF])(pEm);
        {
            s32 off = (pEm->weaponType & 0xFFF) * 24;
            u8 *p = &Pl_weapon_tbl[gunJtgIndex[jtg] * 8];
            initWeaponAttr(pEm, (void *)(off + (s32)p));
        }
        ((u8 *)pEm)[7] = 1;
        stageSoundEffect(0x10B0001, pEm->pos);
        {
            s32 j = (pEm->weaponType & 0xFFF) - 2;
            padVibFadeSet(0xF, 0, gWeaponVibrationTable[j * 6], 0);
        }
        setWeaponPartTimer(pEm);
        if (updateMotionSequence((u8 *)pEm, motionParam1, motionParam2, 0x200) != 0) {
            pEm->move = 0x7000B;
            ((u8 *)pEm)[7] = 2;
        }
        break;
    case 1:
        setWeaponPartTimer(pEm);
        if (updateMotionSequence((u8 *)pEm, motionParam1, motionParam2, 0x200) != 0) {
            pEm->move = 0x7000B;
            ((u8 *)pEm)[7] = 2;
        }
        break;
    case 2:
        setWeaponPartTimer(pEm);
        Room_player_flg[0] |= 1;
        {
            s32 off = (pEm->weaponType & 0xFFF) * 24;
            u8 *p = &Pl_weapon_tbl[gunJtgIndex[jtg] * 8];
            Weapon_at_ck(pEm, (((pEm->weaponType & 0xFFF) - 1) << 16) | jtg,
                          (void *)(off + (s32)p));
        }
        updateMotionSequence((u8 *)pEm, motionParam1, motionParam2, 0x200);
        ((void (*)(void *))pl_mv05_t2_spr[pEm->weaponType & 0xFFF])(pEm);
        if ((inputFlags & 0x100) == 0) {
            pEm->routine23 = 3;
            stageSoundEffect(0x10C0001, pEm->pos);
            return;
        }
        if ((inputFlags & 0x40) == 0) {
            ((u8 *)pEm)[7] = 3;
            return;
        }
        if (pEm->water != 0 && pEm->water < pEm->ground && (((u8 *)&pEm->move)[1] & 3) == 0) {
            Pl_water(pEm);
        }
        break;
    case 3:
        pEm->move = 0x7000D;
        ((u8 *)pEm)[7] = 4;
        pEm->spdXLo = 0;
        stageSoundEffect(0x10C0001, pEm->pos);
    case 4:
        ((u8 *)pEm)[7] += updateMotionSequence((u8 *)pEm, motionParam1, motionParam2, 0x200);
        if (inputFlags & 0x40) {
            if (checkEquippedItemUsable(pEm->weaponType & 0xFFF) != 0) {
                pEm->routine23 = 0x102;
                return;
            }
            if (gKeyTrigger & 0x40) {
                if (hasMixItemInInventory() != 0) {
                    pEm->routine23 = 4;
                } else {
                    stageSoundEffect(0x1010001, pEm->pos);
                }
            }
        }
        break;
    case 5:
        pEm->routine23 = 1;
        break;
    }
    if (inputFlags & 8) {
        pEm->dirY -= 8;
    }
    if (inputFlags & 2) {
        pEm->dirY += 8;
    }
}
