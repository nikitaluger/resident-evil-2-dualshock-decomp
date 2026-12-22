/* identical to func_80064814 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits)
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 isFacingAwayFrom(void *, void *);
s16 getDirectionAngle(s32, s32, s32, s32);
M2C_UNK turnTowardPoint(void *, s32, s32, M2C_UNK);
s32 getTurnDirection(void *, s32, s32, M2C_UNK);
s32 randByte();
M2C_UNK tryPlayerLedgeClimbOrDrop(void *);
extern u8 gPlayerWork[];
extern void *gNearestEnemy;
extern u16 gNearestEnemyDist;

/**
 * Updates an enemy's pursuit AI: tracks the nearest target, picks turn/approach directions, and
 * selects movement/attack states based on distance and timers.
 */
void updateEnemyPursuitAI(void *pEm) {
    M2C_UNK var_a3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_a1;
    s32 var_a2;
    u32 temp_s3;
    u16 temp_v0;
    u16 temp_v1;
    void *temp_s2;

    temp_s2 = gNearestEnemy;
    temp_s3 = gNearestEnemyDist;
    if (M2C_FIELD(pEm, s32 *, 0x110) & 1) {
        if (!(M2C_FIELD(pEm, u16 *, 0x21C) & 0x1000)) {
            temp_v0 = M2C_FIELD(pEm, u16 *, 0x224) + 1;
            M2C_FIELD(pEm, u16 *, 0x224) = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                M2C_FIELD(pEm, u16 *, 0x21C) = (u16) (M2C_FIELD(pEm, u16 *, 0x21C) | 0x1000);
                temp_s0 = randByte();
                temp_s0_2 = (((temp_s0 >> (randByte() & 3)) & 1) << 8) - 0x880;
                M2C_FIELD(pEm, u16 *, 0x224) = 0xFU;
                M2C_FIELD(pEm, s16 *, 0x220) = (s16) (M2C_FIELD(pEm, u16 *, 0x76) - temp_s0_2);
                if (temp_s2 != NULL) {
                    if (temp_s3 < 0xBB8U) {
                        M2C_FIELD(pEm, s16 *, 0x220) = getDirectionAngle(M2C_FIELD(pEm, s32 *, 0x38), M2C_FIELD(pEm, s32 *, 0x40), M2C_FIELD(temp_s2, s32 *, 0x38), M2C_FIELD(temp_s2, s32 *, 0x40));
                        M2C_FIELD(pEm, u16 *, 0x224) = 0x1EU;
                    }
                }
                goto block_23;
            }
        }
        if (!(M2C_FIELD(pEm, s32 *, 0x110) & 1)) {
            goto block_7;
        }
        goto block_9;
    }
block_7:
    if (!(M2C_FIELD(pEm, u16 *, 0x21C) & 0x1000)) {
        M2C_FIELD(pEm, u16 *, 0x224) = 0U;
    }
block_9:
    if (M2C_FIELD(pEm, u16 *, 0x21C) & 0x2000) {
        if (temp_s2 != NULL) {
            if (temp_s3 >= 0x1388U) {
                if (temp_s3 >= 0x1B59U) {
                    M2C_FIELD(pEm, s32 *, 4) = 1;
                    return;
                }
                turnTowardPoint(pEm, M2C_FIELD(temp_s2, s32 *, 0x38), M2C_FIELD(temp_s2, s32 *, 0x40), -0x28);
                goto block_15;
            }
            goto block_23;
        }
block_15:
        if ((u16) M2C_FIELD(pEm, u16 *, 0x21E) < 0xFA0U) {
            M2C_FIELD(pEm, u16 *, 0x21C) = (u16) (M2C_FIELD(pEm, u16 *, 0x21C) & 0xDFFF);
        }
    } else {
        temp_v1 = M2C_FIELD(pEm, u16 *, 0x21E);
        if (temp_v1 >= 0x1F41U) {
            M2C_FIELD(pEm, s32 *, 4) = 1;
            M2C_FIELD(pEm, u16 *, 0x21C) = (u16) (M2C_FIELD(pEm, u16 *, 0x21C) | 0x2000);
            M2C_FIELD(pEm, s16 *, 0x158) = 0;
            M2C_FIELD(pEm, u16 *, 0x21C) = (u16) (M2C_FIELD(pEm, u16 *, 0x21C) & 0xEFFF);
            return;
        }
        if (temp_v1 < 0x96U) {
            M2C_FIELD(pEm, s32 *, 4) = 0xB01;
            return;
        }
        if (temp_v1 >= 0x7D1U) {
block_23:
            M2C_FIELD(pEm, s32 *, 4) = 0x201;
            return;
        }
        if ((temp_v1 < 0x7D0U) && (gPlayerWork[5] == 2) && (isFacingAwayFrom(pEm, gPlayerWork) == 0)) {
            M2C_FIELD(pEm, s32 *, 4) = 0x301;
            return;
        }
        if (temp_s2 != NULL) {
            if ((temp_s3 < 0x5DCU) && (getTurnDirection(pEm, M2C_FIELD(temp_s2, s32 *, 0x38), M2C_FIELD(temp_s2, s32 *, 0x40), 0x4B0) == 0) && (var_a3 = -0x28, ((M2C_FIELD(pEm, s32 *, 0x110) & 1) == 0))) {
                var_a1 = M2C_FIELD(temp_s2, s32 *, 0x38);
                var_a2 = M2C_FIELD(temp_s2, s32 *, 0x40);
            } else {
                goto block_34;
            }
          turnTowardPoint(pEm, var_a1, var_a2, var_a3);
        } else {
block_34:
            var_a1 = (s32) M2C_FIELD(pEm, s16 *, 0x1C4);
            var_a2 = (s32) M2C_FIELD(pEm, s16 *, 0x1C6);
            var_a3 = 0x28;
          turnTowardPoint(pEm, var_a1, var_a2, var_a3);
        }
        tryPlayerLedgeClimbOrDrop(pEm);
    }
}
