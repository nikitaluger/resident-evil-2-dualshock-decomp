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

extern s32 gSystemFlg[];
extern s16 gPlayerLife;
extern s16 gExBattleCharacter;
extern u16 gPlayerStatus;
extern u8 gPlayerHitFlags;

/**
 * Applies damage to the player's life (0x156 of the player work) and resolves the hit. Clamps the life
 * at 0 and sets the down flag 0x1000 when the player is knocked down, or flags a fatal hit. Returns 1
 * for a knockdown, 2 when the hit is fatal, and 0 otherwise.
 */
u32 applyPlayerDamage(s32 damage, u32 mode) {
    s8 *pPlayer;

    pPlayer = (s8 *)&gPlayerStatus - 0x154;
    if (((gSystemFlg[0] & 0x40) || (gPlayerLife > 120)) && damage < 41) {
        damage += damage >> 1;
    }
    if (gExBattleCharacter == 3) {
        if (damage < 30) {
            damage *= 5;
        } else if (damage < 60) {
            damage <<= 1;
        }
    }
    M2C_FIELD(pPlayer, u16 *, 0x156) = M2C_FIELD(pPlayer, u16 *, 0x156) - damage;

    if (mode == 1) {
        if ((s16)M2C_FIELD(pPlayer, u16 *, 0x156) < 0) {
            M2C_FIELD(pPlayer, s16 *, 0x156) = 0;
            M2C_FIELD(pPlayer, u16 *, 0x154) |= 0x1000;
            return 1;
        }
        return 0;
    }

    if (mode == 0) {
        if ((s16)M2C_FIELD(pPlayer, u16 *, 0x156) < 0) {
            if (((s16)M2C_FIELD(pPlayer, u16 *, 0x156) >= -14) && !(M2C_FIELD(pPlayer, u16 *, 0x154) & 0x1000)) {
                M2C_FIELD(pPlayer, s16 *, 0x156) = 0;
                M2C_FIELD(pPlayer, u16 *, 0x154) |= 0x1000;
                return 1;
            }
            M2C_FIELD(pPlayer, u8 *, 0x1D3) |= 0x80;
            gSystemFlg[0] |= 0x04000000;
            return 2;
        }
        return 0;
    }
}
