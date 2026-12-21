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

s32 isTargetInFrontCone(void *, void *);
s16 getDirectionAngle(s32, s32, s32, s32);
M2C_UNK turnTowardPoint(void *, s32, s32, M2C_UNK);
s32 getTurnDirection(void *, s32, s32, M2C_UNK);
s32 Rnd();
M2C_UNK playerClimbCheck(void *);
extern u8 gPlayerWork[];
extern void *gNearEnemies;
extern u16 gNearEnemyDist;

/**
 * Decides an enemy's pursuit action based on distance and flags, choosing to face, approach, retreat,
 * attack, or climb toward the player.
 */
void updateEnemyPursuitAI(void *em) {
    M2C_UNK turnStep;
    s32 rnd;
    s32 angleOffset;
    s32 targetX;
    s32 targetZ;
    u32 nearDist;
    u16 timer;
    u16 dist;
    void *nearEnemy;

    nearEnemy = gNearEnemies;
    nearDist = gNearEnemyDist;
    if (M2C_FIELD(em, s32 *, 0x110) & 1) {
        if (!(M2C_FIELD(em, u16 *, 0x21C) & 0x1000)) {
            timer = M2C_FIELD(em, u16 *, 0x224) + 1;
            M2C_FIELD(em, u16 *, 0x224) = timer;
            if ((s16) timer >= 0x3D) {
                M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) | 0x1000);
                rnd = Rnd();
                angleOffset = (((rnd >> (Rnd() & 3)) & 1) << 8) - 0x880;
                M2C_FIELD(em, u16 *, 0x224) = 0xFU;
                M2C_FIELD(em, s16 *, 0x220) = (s16) (M2C_FIELD(em, u16 *, 0x76) - angleOffset);
                if (nearEnemy != NULL) {
                    if (nearDist < 0xBB8U) {
                        M2C_FIELD(em, s16 *, 0x220) = getDirectionAngle(M2C_FIELD(em, s32 *, 0x38), M2C_FIELD(em, s32 *, 0x40), M2C_FIELD(nearEnemy, s32 *, 0x38), M2C_FIELD(nearEnemy, s32 *, 0x40));
                        M2C_FIELD(em, u16 *, 0x224) = 0x1EU;
                    }
                }
                goto block_23;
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
    if (M2C_FIELD(em, u16 *, 0x21C) & 0x2000) {
        if (nearEnemy != NULL) {
            if (nearDist >= 0x1388U) {
                if (nearDist >= 0x1B59U) {
                    M2C_FIELD(em, s32 *, 4) = 1;
                    return;
                }
                turnTowardPoint(em, M2C_FIELD(nearEnemy, s32 *, 0x38), M2C_FIELD(nearEnemy, s32 *, 0x40), -0x28);
                goto block_15;
            }
            goto block_23;
        }
block_15:
        if ((u16) M2C_FIELD(em, u16 *, 0x21E) < 0xFA0U) {
            M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) & 0xDFFF);
        }
    } else {
        dist = M2C_FIELD(em, u16 *, 0x21E);
        if (dist >= 0x1F41U) {
            M2C_FIELD(em, s32 *, 4) = 1;
            M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) | 0x2000);
            M2C_FIELD(em, s16 *, 0x158) = 0;
            M2C_FIELD(em, u16 *, 0x21C) = (u16) (M2C_FIELD(em, u16 *, 0x21C) & 0xEFFF);
            return;
        }
        if (dist < 0x96U) {
            M2C_FIELD(em, s32 *, 4) = 0xB01;
            return;
        }
        if (dist >= 0x7D1U) {
block_23:
            M2C_FIELD(em, s32 *, 4) = 0x201;
            return;
        }
        if ((dist < 0x7D0U) && (gPlayerWork[5] == 2) && (isTargetInFrontCone(em, gPlayerWork) == 0)) {
            M2C_FIELD(em, s32 *, 4) = 0x301;
            return;
        }
        if (nearEnemy != NULL) {
            if ((nearDist < 0x5DCU) && (getTurnDirection(em, M2C_FIELD(nearEnemy, s32 *, 0x38), M2C_FIELD(nearEnemy, s32 *, 0x40), 0x4B0) == 0) && (turnStep = -0x28, ((M2C_FIELD(em, s32 *, 0x110) & 1) == 0))) {
                targetX = M2C_FIELD(nearEnemy, s32 *, 0x38);
                targetZ = M2C_FIELD(nearEnemy, s32 *, 0x40);
            } else {
                goto block_34;
            }
          turnTowardPoint(em, targetX, targetZ, turnStep);
        } else {
block_34:
            targetX = (s32) M2C_FIELD(em, s16 *, 0x1C4);
            targetZ = (s32) M2C_FIELD(em, s16 *, 0x1C6);
            turnStep = 0x28;
          turnTowardPoint(em, targetX, targetZ, turnStep);
        }
        playerClimbCheck(em);
    }
}
