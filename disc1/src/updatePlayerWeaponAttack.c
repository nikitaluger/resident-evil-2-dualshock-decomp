typedef struct {
    u8 pad000[6];
    u16 f006;
    u8 pad008[0x30];
    u8 buf38[0x3E];
    u16 f076;
    u8 pad078[0x94];
    s16 f10C;
    u16 f10E;
    u8 pad110[0x34];
    u16 f144;
    u8 pad146[6];
    s32 f14C;
    u8 pad150[4];
    u16 f154;
    u8 pad156[0x15];
    u8 f16B;
    u8 pad16C[0x2C];
    void *f198;
    u8 pad19C[0x26];
    s16 f1C2;
} S47C6C;

typedef struct { s16 h[5]; } T10;

extern s16 D_8001106C[];
extern s16 D_80011078[];
extern u32 pl_mv05_t2_init[];
extern u32 pl_mv05_t2_spr[];
extern u8 gunJtgIndex[];
extern u8 gWeaponVibrationTable[];
extern u8 Pl_weapon_tbl[];
extern s32 gKeyTrigger;

void checkHandAim(void *arg0, s32 arg1, s16 arg2);
void initWeaponAttr(void *, void *);
void Weapon_at_ck(void *, s32, void *);
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 stageSoundEffect(u32 arg0, void *arg1);
void padVibFadeSet(int arg0, int arg1, int arg2, int arg3);
s32 checkEquippedItemUsable(u32 arg0);
s32 hasMixItemInInventory(void);
void Pl_water(void *arg0);
s32 Tama_decrease_i(u32 arg0, s32 arg1);
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);

/**
 * Updates the player weapon attack state machine: initializes per-weapon motion/sound,
 * advances attack animation, applies weapon hit checks, and handles fire/cancel input transitions.
 */
void updatePlayerWeaponAttack(S47C6C *ent, u32 motionParam1, u32 motionParam2, s32 inputFlags) {
    s16 startMotions[5];
    s16 endMotions[5];
    u8 playerKind;

    *(T10 *)&startMotions[0] = *(T10 *)&D_8001106C[0];
    *(T10 *)&endMotions[0] = *(T10 *)&D_80011078[0];
    checkHandAim(ent, *(s32 *)((u8 *)ent->f198 + 0x9C8), ent->f10E & 0xFFF);
    playerKind = ((u32 *)ent)[0] >> 29;
    switch (((u8 *)ent)[7]) {
    case 0:
        ent->f14C = startMotions[ent->f154 >> 13] + 0x70000;
        ((void (*)(void *))pl_mv05_t2_init[ent->f10E & 0xFFF])(ent);
        {
            s32 weaponIndex = (ent->f10E & 0xFFF) - 2;
            padVibFadeSet(0xA, 0, gWeaponVibrationTable[weaponIndex * 6], 0);
        }
    case 1:
        ((u8 *)&ent->f14C)[0] = startMotions[ent->f154 >> 13];
        ((u8 *)&ent->f14C)[2] = 7;
        {
            s32 weaponTableOffset = (ent->f10E & 0xFFF) * 24;
            u8 *attackTableBase = &Pl_weapon_tbl[gunJtgIndex[playerKind] * 8];
            initWeaponAttr(ent, (void *)(weaponTableOffset + (s32)attackTableBase));
        }
        ((u8 *)ent)[7] = 2;
        ((u8 *)ent)[0x16B] = 9;
    case 2:
        if ((ent->f10E & 0xFFF) == 0xF) {
            if ((((u8 *)&ent->f14C)[1] % 3) == 0) {
                if (Tama_decrease_i(0xF, 0) == 0) {
                    ((u8 *)ent)[7] = 3;
                    return;
                }
            }
        } else if (Tama_decrease_i(ent->f10E & 0xFFF, 0) == 0) {
            ((u8 *)ent)[7] = 3;
            return;
        }
        Room_player_flg[0] |= 1;
        {
            s32 weaponTableOffset = (ent->f10E & 0xFFF) * 24;
            u8 *attackTableBase = &Pl_weapon_tbl[gunJtgIndex[playerKind] * 8];
            Weapon_at_ck(ent, (((ent->f10E & 0xFFF) - 1) << 16) | playerKind, (void *)(weaponTableOffset + (s32)attackTableBase));
        }
        updateMotionSequence((u8 *)ent, motionParam1, motionParam2, 0x200);
        ((void (*)(void *))pl_mv05_t2_spr[ent->f10E & 0xFFF])(ent);
        if ((inputFlags & 0x100) == 0) {
            ent->f006 = 3;
            return;
        }
        if (inputFlags & 0x10) {
            if ((ent->f154 & 0x8000) == 0) {
                ((u8 *)ent)[7] = 1;
                ent->f154 = (ent->f154 & 0x1FFF) | 0x8000;
                if ((ent->f10E & 0xFFF) == 0x10) {
                    stageSoundEffect(0x10D0001, ent->buf38);
                    padVibSet0(4, 0);
                    padVibSet1(5, 0xFA, 0);
                }
                return;
            }
        }
        if (inputFlags & 0x20) {
            if ((ent->f154 & 0x2000) == 0) {
                ((u8 *)ent)[7] = 1;
                ent->f154 = (ent->f154 & 0x1FFF) | 0x2000;
                if ((ent->f10E & 0xFFF) == 0x10) {
                    stageSoundEffect(0x10D0001, ent->buf38);
                    padVibSet0(4, 0);
                    padVibSet1(5, 0xFA, 0);
                }
                return;
            }
        }
        if ((inputFlags & 0x30) == 0 && (ent->f154 & 0x4000) == 0) {
            ((u8 *)ent)[7] = 1;
            ent->f154 = (ent->f154 & 0x1FFF) | 0x4000;
            if ((ent->f10E & 0xFFF) == 0x10) {
                stageSoundEffect(0x10D0001, ent->buf38);
            }
            return;
        }
        if ((inputFlags & 0x40) == 0) {
            ((u8 *)ent)[7] = 3;
            return;
        }
        if (ent->f10C != 0 && ent->f10C < ent->f1C2 && (((u8 *)&ent->f14C)[1] & 3) == 0) {
            Pl_water(ent);
        }
        break;
    case 3:
        ent->f14C = endMotions[ent->f154 >> 13] + 0x70000;
        ((u8 *)ent)[7] = 4;
    case 4:
        ((u8 *)ent)[7] += updateMotionSequence((u8 *)ent, motionParam1, motionParam2, 0x200);
        if (inputFlags & 0x40) {
            if (checkEquippedItemUsable(ent->f10E & 0xFFF) != 0) {
                ent->f006 = 0x102;
                return;
            }
            if (gKeyTrigger & 0x40) {
                if (hasMixItemInInventory() != 0) {
                    ent->f006 = 4;
                } else {
                    stageSoundEffect(0x1010001, ent->buf38);
                }
            }
        }
        break;
    case 5:
        ent->f006 = 1;
        break;
    }
    if (inputFlags & 8) {
        ent->f076 -= 0x20;
    }
    if (inputFlags & 2) {
        ent->f076 += 0x20;
    }
}
