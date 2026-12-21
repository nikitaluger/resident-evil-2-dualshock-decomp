#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 gSysFlag[];
extern s16 gPlayerLife;
extern s16 D_800D47E2;

/* Player character entity work. Only the fields used below are named; the
 * rest is still padding. gPlayerLife is another name for hp. */
typedef struct PlayerWork {
    u8 pad000[0x154];
    u16 flags154;  /* 0x154: bit 0x1000 = a lethal hit was already survived once */
    u16 hp;        /* 0x156: health */
    u8 pad158[0x7B];
    u8 flags1D3;   /* 0x1D3: non-zero = dead; bit 0x80 is set on a killing hit */
} PlayerWork;
extern PlayerWork gPlayerWork;

/**
 * Applies damage to the player: scales it by game mode and health, subtracts
 * it from the player's HP and returns what happened (0 = still standing,
 * 1 = survived a near-lethal hit at 0 HP, 2 = died).
 */
u32 damagePlayer(s32 damage, u32 mode) {
    PlayerWork *pPl;

    pPl = &gPlayerWork;
    if (((gSysFlag[0] & 0x40) || (gPlayerLife > 120)) && damage < 41) {
        damage += damage >> 1;
    }
    if (D_800D47E2 == 3) {
        if (damage < 30) {
            damage *= 5;
        } else if (damage < 60) {
            damage <<= 1;
        }
    }
    pPl->hp = pPl->hp - damage;

    if (mode == 1) {
        if ((s16)pPl->hp < 0) {
            pPl->hp = 0;
            pPl->flags154 |= 0x1000;
            return 1;
        }
        return 0;
    }

    if (mode == 0) {
        if ((s16)pPl->hp < 0) {
            if (((s16)pPl->hp >= -14) && !(pPl->flags154 & 0x1000)) {
                pPl->hp = 0;
                pPl->flags154 |= 0x1000;
                return 1;
            }
            pPl->flags1D3 |= 0x80;
            gSysFlag[0] |= 0x04000000;
            return 2;
        }
        return 0;
    }
}
