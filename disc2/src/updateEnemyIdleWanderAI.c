/* identical to func_80064ACC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
void stepTurnTowardAngle(u8 *, s16, s16);
s32 randByte();
M2C_UNK tryPlayerLedgeClimbOrDrop(void *);
extern void *gNearestEnemy;
extern u16 gNearestEnemyDist;

/**
 * Updates an enemy's idle/wander behaviour: it advances turn timers and flags, turns toward the
 * nearest enemy when one is close, and switches between pursuit, ledge climb/drop and state changes
 * based on distance.
 */
void updateEnemyIdleWanderAI(void *enemy) {
    s32 turnStep;
    s32 randValue;
    s32 angleOffset;
    s32 targetX;
    s32 targetZ;
    u32 nearestEnemyDist;
    u16 timer;
    u16 nextTimer;
    u16 targetDist;
    void *nearestEnemy;

    nearestEnemy = gNearestEnemy;
    nearestEnemyDist = gNearestEnemyDist;
    if (M2C_FIELD(enemy, s32 *, 0x110) & 1) {
        if (!(M2C_FIELD(enemy, u16 *, 0x21C) & 0x1000)) {
            timer = M2C_FIELD(enemy, u16 *, 0x224) + 1;
            M2C_FIELD(enemy, u16 *, 0x224) = timer;
            if ((s16) timer >= 0x3D) {
                M2C_FIELD(enemy, u16 *, 0x21C) = (u16) (M2C_FIELD(enemy, u16 *, 0x21C) | 0x1000);
                randValue = randByte();
                angleOffset = (((randValue >> (randByte() & 3)) & 1) << 8) - 0x880;
                M2C_FIELD(enemy, u16 *, 0x224) = 0xFU;
                M2C_FIELD(enemy, s16 *, 0x220) = (s16) (M2C_FIELD(enemy, u16 *, 0x76) - angleOffset);
                if (nearestEnemy != NULL) {
                    if (nearestEnemyDist < 0xBB8U) {
                        M2C_FIELD(enemy, s16 *, 0x220) = getDirectionAngle(M2C_FIELD(enemy, s32 *, 0x38), M2C_FIELD(enemy, s32 *, 0x40), M2C_FIELD(nearestEnemy, s32 *, 0x38), M2C_FIELD(nearestEnemy, s32 *, 0x40));
                        M2C_FIELD(enemy, u16 *, 0x224) = 0x1EU;
                    }
                }
                M2C_FIELD(enemy, s32 *, 4) = 0x201;
                return;
            }
        }
        if (!(M2C_FIELD(enemy, s32 *, 0x110) & 1)) {
            goto block_7;
        }
        goto block_9;
    }
block_7:
    if (!(M2C_FIELD(enemy, u16 *, 0x21C) & 0x1000)) {
        M2C_FIELD(enemy, u16 *, 0x224) = 0U;
    }
block_9:
    if (M2C_FIELD(enemy, u16 *, 0x21C) & 0x1000) {
        if (M2C_FIELD(enemy, s16 *, 0x224) != 0) {
            stepTurnTowardAngle(enemy, M2C_FIELD(enemy, s16 *, 0x220), 0x50);
            nextTimer = M2C_FIELD(enemy, u16 *, 0x224) - 1;
            M2C_FIELD(enemy, u16 *, 0x224) = nextTimer;
            if ((nextTimer << 0x10) == 0) {
                M2C_FIELD(enemy, u16 *, 0x21C) = (u16) (M2C_FIELD(enemy, u16 *, 0x21C) & 0xEFFF);
            }
            return;
        }
    }
    if (M2C_FIELD(enemy, u16 *, 0x21C) & 0x2000) {
        if (nearestEnemy != NULL) {
            if (nearestEnemyDist >= 0x1B59U) {
                M2C_FIELD(enemy, s32 *, 4) = 1;
                return;
            }
            turnTowardPoint(enemy, M2C_FIELD(nearestEnemy, s32 *, 0x38), M2C_FIELD(nearestEnemy, s32 *, 0x40), -0x38);
        }
        if ((u16) M2C_FIELD(enemy, u16 *, 0x21E) < 0xBB8U) {
            M2C_FIELD(enemy, u16 *, 0x21C) = (u16) (M2C_FIELD(enemy, u16 *, 0x21C) & 0xDFFF);
        }
    } else {
        targetDist = M2C_FIELD(enemy, u16 *, 0x21E);
        if (targetDist >= 0x1F41U) {
            M2C_FIELD(enemy, s32 *, 4) = 1;
            M2C_FIELD(enemy, u16 *, 0x21C) = (u16) (M2C_FIELD(enemy, u16 *, 0x21C) | 0x2000);
            M2C_FIELD(enemy, s16 *, 0x158) = 0;
            M2C_FIELD(enemy, u16 *, 0x21C) = (u16) (M2C_FIELD(enemy, u16 *, 0x21C) & 0xEFFF);
            return;
        }
        if (targetDist < 0x3E8U) {
            M2C_FIELD(enemy, s32 *, 4) = 0x101;
            return;
        }
        if (nearestEnemy != NULL) {
            if ((nearestEnemyDist < 0x7D0U) && (getTurnDirection(enemy, M2C_FIELD(nearestEnemy, s32 *, 0x38), M2C_FIELD(nearestEnemy, s32 *, 0x40), 0x400) == 0) && (turnStep = -0x48, ((M2C_FIELD(enemy, s32 *, 0x110) & 1) == 0))) {
                targetX = M2C_FIELD(nearestEnemy, s32 *, 0x38);
                targetZ = M2C_FIELD(nearestEnemy, s32 *, 0x40);
            } else {
                goto block_34;
            }
          turnTowardPoint(enemy, targetX, targetZ, turnStep);
        } else {
block_34:
            targetX = (s32) M2C_FIELD(enemy, s16 *, 0x1C4);
            targetZ = (s32) M2C_FIELD(enemy, s16 *, 0x1C6);
            turnStep = 0x48;
          turnTowardPoint(enemy, targetX, targetZ, turnStep);
        }
        tryPlayerLedgeClimbOrDrop(enemy);
    }
}
