#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_UNALIGNED32(expr) (*(u32 *)(void *)&(expr))
#endif

typedef struct { s16 h[5]; } S11010;

u32 updateMotionSequence(u8 *, u32, u32, u32);
void initWeaponAttr(void *, void *);
void setPlayerWeaponVibration(u8 *);
s32 isEventFlagSet(s32, u32);
M2C_UNK spawnGunFlashEffect(u8 *, void *);
M2C_UNK Weapon_at_ck(u8 *, s32, void *);
M2C_UNK checkHandAim(u8 *, s32, s32);
M2C_UNK Pl_water(u8 *);
s32 checkEquippedItemUsable(s32);
M2C_UNK Tama_decrease_i(s32, M2C_UNK);
extern S11010 aimMotionTbl;
extern u8 Pl_weapon_tbl[];
typedef struct { u8 f0; u8 pad[2]; } Row_D_800A6D7A;
extern Row_D_800A6D7A Pl_weapon_kyan[];
extern u8 gunJtgIndex[];
extern s32 pl_mv05_t2_init[];
extern s32 pl_mv05_t2_spr[];
extern M2C_UNK Common_flg;
extern u16 Room_player_flg[];

/**
 * Per-frame update for the player's equipped weapon: initialises the weapon on first use, updates
 * aim/fire state from the input mask, applies left/right recoil, advances the motion sequence and runs
 * the weapon's motion-table handlers and water splash effect.
 */
void updatePlayerWeapon(u8 *pEm, u32 pKan, u32 pSeq, s32 Key) {
    s16 motTbl[5];
    s16 water;
    s32 jtg32;
    u8 jtg;
    u8 moveCnt;
    s32 wepType;

    *(S11010 *)motTbl = aimMotionTbl;
    if (M2C_FIELD(pEm, u8 *, 7) == 0) {
        M2C_FIELD(pEm, u8 *, 7) = 1U;
        M2C_FIELD(pEm, s32 *, 0x14C) = (s32) ((&motTbl[0])[(u16) M2C_FIELD(pEm, u16 *, 0x154) >> 0xD] + 0x70000);
        Room_player_flg[0] |= 1;
        ((void (*)(u8*))pl_mv05_t2_init[M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF])(pEm);
        M2C_FIELD(pEm, s32 *, 0x144) = 0;
        M2C_FIELD(pEm, s16 *, 0x148) = 0;
    }
    checkHandAim(pEm, M2C_FIELD(M2C_FIELD(pEm, M2C_UNK **, 0x198), s32 *, 0x9C8), M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF);
    jtg = M2C_FIELD(pEm, u32 *, 0) >> 0x1D;
    if (isEventFlagSet((s32) &Common_flg, 0x7EU) != 0) {
        if (M2C_FIELD(pEm, u8 *, 0x14D) == 3) {
            M2C_FIELD(pEm, u8 *, 0x14D) = 0xAU;
            M2C_FIELD(pEm, s8 *, 0x14E) = 3;
        }
    }
    if (M2C_FIELD(pEm, u8 *, 0x14D) != 0) {
        if ((M2C_FIELD(pEm, u8 *, 0x14D) == 3) || (M2C_FIELD(pEm, u8 *, 0x14D) == 6)) {
            if (!(Key & 0x40) || (checkEquippedItemUsable(M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) == 0)) {
                M2C_FIELD(pEm, u8 *, 0x14D) = 0xAU;
                M2C_FIELD(pEm, s8 *, 0x14E) = 3;
            } else {
                goto block_12;
            }
        }
    } else {
block_12:
        do {
        initWeaponAttr(pEm, (u8 *)Pl_weapon_tbl + ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) * 0x18) + (gunJtgIndex[jtg & 0xFF] * 8));
        } while (0);
        Tama_decrease_i(M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF, 0);
        spawnGunFlashEffect(pEm, (u8 *) M2C_FIELD(pEm, M2C_UNK **, 0x198) + 0x764);
        setPlayerWeaponVibration(pEm);
    }
    jtg32 = jtg & 0xFF;
    wepType = M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF;
    Weapon_at_ck(pEm, ((wepType - 1) << 0x10) | jtg32, (u8 *)Pl_weapon_tbl + (wepType * 0x18) + (gunJtgIndex[jtg32] * 8));
    if (Key & 8) {
        M2C_FIELD(pEm, u16 *, 0x76) = (u16) (M2C_FIELD(pEm, u16 *, 0x76) - 8);
    }
    if (Key & 2) {
        M2C_FIELD(pEm, u16 *, 0x76) = (u16) (M2C_FIELD(pEm, u16 *, 0x76) + 8);
    }
    if (!(Key & 0x100)) {
        if ((Pl_weapon_kyan[(M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) - 1].f0 & 0x7F) < (u8) M2C_FIELD(pEm, u8 *, 0x14D)) {
            M2C_FIELD(pEm, s16 *, 6) = 1;
            M2C_FIELD(pEm, s32 *, 0x144) = 0;
            M2C_FIELD(pEm, s16 *, 0x148) = 0;
            return;
        }
    }
    if (updateMotionSequence(pEm, pKan, pSeq, 0x200U) != 0) {
        M2C_FIELD(pEm, s16 *, 6) = 1;
        M2C_FIELD(pEm, s32 *, 0x144) = 0;
        M2C_FIELD(pEm, s16 *, 0x148) = 0;
    }
    water = M2C_FIELD(pEm, s16 *, 0x10C);
    if ((water != 0) && (water < M2C_FIELD(pEm, s16 *, 0x1C2))) {
        moveCnt = M2C_FIELD(pEm, u8 *, 0x14D);
        if ((moveCnt < 6U) && (moveCnt & 1)) {
            Pl_water(pEm);
        }
    }
    ((void (*)(u8*))pl_mv05_t2_spr[M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF])(pEm);
}
