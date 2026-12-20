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

s16 getDirectionAngle(s32, s32, s32, s32);
M2C_UNK turnTowardPoint(void *, s32, s32, M2C_UNK);
s32 getTurnDirection(void *, s32, s32, M2C_UNK);
void turnAngleToward(u8 *, s16, s16);
s32 Rnd();
M2C_UNK playerClimbCheck(void *);
extern void *gNearEnemies;
extern u16 gNearEnemyDist;

/**
 * Updates an enemy's idle wander AI, choosing random turn targets or facing a nearby enemy/player and
 * switching movement states based on distance thresholds.
 */
void updateEnemyIdleWanderAI(void *em) {
    s32 var_a3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_a1;
    s32 var_a2;
    u32 nearDist;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1;
    void *nearEnemy;

    nearEnemy = gNearEnemies;
    nearDist = gNearEnemyDist;
    if (M2C_FIELD(em, s32 *, 0x110) & 1) {
        if (!(M2C_FIELD(em, u16 *, 0x21C) & 0x1000)) {
            temp_v0 = M2C_FIELD(em, u16 *, 0x224) + 1;
            M2C_FIELD(em, u16 *, 0x224) = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) | 0x1000);
                temp_s0 = Rnd();
                temp_s0_2 = (((temp_s0 >> (Rnd() & 3)) & 1) << 8) - 0x880;
                M2C_FIELD(em, u16 *, 0x224) = 0xFU;
                M2C_FIELD(em, s16 *, 0x220) = (s16) (M2C_FIELD(em, u16 *, 0x76) - temp_s0_2);
                if (nearEnemy != NULL) {
                    if (nearDist < 0xBB8U) {
                        M2C_FIELD(em, s16 *, 0x220) = getDirectionAngle(M2C_FIELD(em, s32 *, 0x38), M2C_FIELD(em, s32 *, 0x40), M2C_FIELD(nearEnemy, s32 *, 0x38), M2C_FIELD(nearEnemy, s32 *, 0x40));
                        M2C_FIELD(em, u16 *, 0x224) = 0x1EU;
                    }
                }
                M2C_FIELD(em, s32 *, 4) = 0x201;
                return;
            }
        }
        if (!(M2C_FIELD(em, s32 *, 0x110) & 1)) {
            goto block_7;
        }
        goto block_9;
    }
block_7:
    if (!(M2C_FIELD(em, u16 *, 0x21C) & 0x1000)) {
        M2C_FIELD(em, u16 *, 0x224) = 0U;
    }
block_9:
    if (M2C_FIELD(em, u16 *, 0x21C) & 0x1000) {
        if (M2C_FIELD(em, s16 *, 0x224) != 0) {
            turnAngleToward(em, M2C_FIELD(em, s16 *, 0x220), 0x50);
            temp_v0_2 = M2C_FIELD(em, u16 *, 0x224) - 1;
            M2C_FIELD(em, u16 *, 0x224) = temp_v0_2;
            if ((temp_v0_2 << 0x10) == 0) {
                M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) & 0xEFFF);
            }
            return;
        }
    }
    if (M2C_FIELD(em, u16 *, 0x21C) & 0x2000) {
        if (nearEnemy != NULL) {
            if (nearDist >= 0x1B59U) {
                M2C_FIELD(em, s32 *, 4) = 1;
                return;
            }
            turnTowardPoint(em, M2C_FIELD(nearEnemy, s32 *, 0x38), M2C_FIELD(nearEnemy, s32 *, 0x40), -0x38);
        }
        if ((u16) M2C_FIELD(em, u16 *, 0x21E) < 0xBB8U) {
            M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) & 0xDFFF);
        }
    } else {
        temp_v1 = M2C_FIELD(em, u16 *, 0x21E);
        if (temp_v1 >= 0x1F41U) {
            M2C_FIELD(em, s32 *, 4) = 1;
            M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) | 0x2000);
            M2C_FIELD(em, s16 *, 0x158) = 0;
            M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) & 0xEFFF);
            return;
        }
        if (temp_v1 < 0x3E8U) {
            M2C_FIELD(em, s32 *, 4) = 0x101;
            return;
        }
        if (nearEnemy != NULL) {
            if ((nearDist < 0x7D0U) && (getTurnDirection(em, M2C_FIELD(nearEnemy, s32 *, 0x38), M2C_FIELD(nearEnemy, s32 *, 0x40), 0x400) == 0) && (var_a3 = -0x48, ((M2C_FIELD(em, s32 *, 0x110) & 1) == 0))) {
                var_a1 = M2C_FIELD(nearEnemy, s32 *, 0x38);
                var_a2 = M2C_FIELD(nearEnemy, s32 *, 0x40);
            } else {
                goto block_34;
            }
          turnTowardPoint(em, var_a1, var_a2, var_a3);
        } else {
block_34:
            var_a1 = (s32) M2C_FIELD(em, s16 *, 0x1C4);
            var_a2 = (s32) M2C_FIELD(em, s16 *, 0x1C6);
            var_a3 = 0x48;
          turnTowardPoint(em, var_a1, var_a2, var_a3);
        }
        playerClimbCheck(em);
    }
}
