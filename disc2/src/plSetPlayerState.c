/* identical to func_8003C5F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u16 gPlayerDamageFlag;
extern s32 gGameStatusFlag[];
extern s32 gScaHitData;
s32 checkPlayerClimb(s32 arg0);
void plSetupLedgeClimb(void *arg0, s32 arg1, void *arg2);

/**
 * Updates the player's state code and damage/life state from input flags,
 * and starts ledge climbing when the ledge flag is set.
 */
void plSetPlayerState(void *pPlayer, u32 p1, u32 p2) {
    s32 prevLife;
    s8 *pLife = (s8 *)pPlayer + 0x151;
    s32 lifeVal;
    s32 climbRes;

    if ((M2C_FIELD(pPlayer, u8 *, 6) == 0) || (M2C_FIELD(pPlayer, u8 *, 0x14D) == 0)) {
        lifeVal = M2C_FIELD(pPlayer, s16 *, 0x156);
        prevLife = *pLife;
        *pLife = 0;
        if (lifeVal < 0x65) {
            *pLife = 1;
        }
        if (gPlayerDamageFlag != 0) {
            *pLife = 1;
        }
        if (lifeVal < 0x15) {
            *pLife = 2;
        }
        if (prevLife != *pLife) {
            M2C_FIELD(pPlayer, u8 *, 6) = 0;
        }
    }
    if ((p1 & 0xA) != 0) {
        M2C_FIELD(pPlayer, s32 *, 4) = 0x401;
    }
    if ((p1 & 4) != 0) {
        M2C_FIELD(pPlayer, s32 *, 4) = 0x301;
    }
    if ((p1 & 1) != 0) {
        M2C_FIELD(pPlayer, s32 *, 4) = 0x101;
        if ((p1 & 0x200) != 0) {
            M2C_FIELD(pPlayer, s32 *, 4) = 0x201;
        }
    }
    if (((p1 & 0x80) != 0) || ((p2 & 0x80) != 0)) {
        if ((M2C_FIELD(pPlayer, u16 *, 0x112) & 0x10) != 0) {
            plSetupLedgeClimb(pPlayer, 0x1C2, (void *)gScaHitData);
            return;
        }
        climbRes = checkPlayerClimb(M2C_FIELD(pPlayer, u8 *, 8) + 4);
        if (climbRes != 0) {
            return;
        }
        if ((p2 & 0x80) != 0) {
            gGameStatusFlag[0] |= 0x200000;
        }
    }
    if (((p1 & 0x100) != 0) && ((M2C_FIELD(pPlayer, u16 *, 0x10E) & 0xFFF) != 0)) {
        M2C_FIELD(pPlayer, s32 *, 4) = 0x501;
    }
    return;
}
