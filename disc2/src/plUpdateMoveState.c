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
extern s8 gPlStkIn;
extern s8 gAnaMode;
extern u8 gAnaTurnSpeedTbl[];
extern s32 gGameStatusFlag[];

/**
 * Player movement-state update: refreshes the life/condition tier, picks the
 * action state from the held and newly pressed buttons, turns the player at a
 * tier-dependent rotation speed, and sets the climb/ledge action state when
 * the relevant buttons and collision flags are set.
 */
void plUpdateMoveState(void *pEm, u32 key, u32 keyTrg) {
    s32 prevLifeTier;
    s8 *pLifeTier = (s8 *)pEm + 0x151;
    s32 life;
    s32 turnAmount;
    u8 rotSpdTbl[3] = { 0x28, 0x10, 0x10 };

    if ((M2C_FIELD(pEm, u8 *, 6) == 0) || (M2C_FIELD(pEm, u8 *, 0x14D) == 0)) {
        life = M2C_FIELD(pEm, s16 *, 0x156);
        prevLifeTier = *pLifeTier;
        *pLifeTier = 0;
        if (life < 0x65) {
            *pLifeTier = 1;
        }
        if (gPlayerDamageFlag != 0) {
            *pLifeTier = 1;
        }
        if (life < 0x15) {
            *pLifeTier = 2;
        }
        if (prevLifeTier != *pLifeTier) {
            M2C_FIELD(pEm, u8 *, 6) = 0;
        }
    }
    if ((key & 4) == 0) {
        M2C_FIELD(pEm, s32 *, 4) = 0x1;
        if ((key & 0xA) != 0) {
            M2C_FIELD(pEm, s32 *, 4) = 0x401;
        }
        if ((key & 1) != 0) {
            M2C_FIELD(pEm, s32 *, 4) = 0x101;
        }
    } else {
        if ((key & 2) != 0) {
            turnAmount = (s32)rotSpdTbl[M2C_FIELD(pEm, s8 *, 0x151)] * (s32)*(gAnaTurnSpeedTbl + gAnaMode);
            M2C_FIELD(pEm, s16 *, 0x76) = ((gPlStkIn != 0) ? turnAmount / 0x69 : turnAmount / 0x5A) + M2C_FIELD(pEm, s16 *, 0x76);
        }
        if ((key & 8) != 0) {
            turnAmount = (s32)rotSpdTbl[M2C_FIELD(pEm, s8 *, 0x151)] * (s32)*(gAnaTurnSpeedTbl + gAnaMode);
            M2C_FIELD(pEm, s16 *, 0x76) = M2C_FIELD(pEm, s16 *, 0x76) - ((gPlStkIn != 0) ? turnAmount / 0x69 : turnAmount / 0x5A);
        }
        if ((keyTrg & 0x80) != 0) {
            gGameStatusFlag[0] |= 0x200000;
        }
        if (((key & 0x100) != 0) && ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) != 0)) {
            M2C_FIELD(pEm, s32 *, 4) = 0x501;
        }
    }
    return;
}
