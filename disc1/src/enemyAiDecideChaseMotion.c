/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

s32 getTurnDirection();
extern u8 gEnemy1HitFlag;
extern s32 gNearEnemies;
extern u16 gNearEnemyDist;

/**
 * Enemy AI decision for an engaged enemy: turns toward the point at the enemy's target offsets, then
 * refreshes the close-range motion word and attack sub-mode from the distance to the nearest enemy,
 * starting or ending the approach (0x2000) state. Runs from the enemy AI routine table.
 */
void enemyAiDecideChaseMotion(void *pEm) {
    s32 turnDir;
    s32 distRatio;
    s32 pNearEnemy;
    s32 motion;
    u16 flags;
    u16 nearEnemyDist;
    u16 dist;

    pNearEnemy = gNearEnemies;
    nearEnemyDist = gNearEnemyDist;
    turnDir = getTurnDirection(pEm, M2C_FIELD(pEm, s16 *, 0x218), M2C_FIELD(pEm, s16 *, 0x21A), 0x400);
    if (M2C_FIELD(pEm, u8 *, 6) == 0) {
        M2C_FIELD(pEm, s8 *, 0x151) = 0;
        distRatio = (s32) (M2C_FIELD(pEm, s16 *, 0x156) << 0xC) / (s16) M2C_FIELD(pEm, s16 *, 0x162);
        if (gEnemy1HitFlag & 1) {
            M2C_FIELD(pEm, s8 *, 0x151) = 1;
        }
        if (distRatio < 0x7D0) {
            M2C_FIELD(pEm, s8 *, 0x151) = 1;
        }
        if (distRatio < 0x320) {
            M2C_FIELD(pEm, s8 *, 0x151) = 2;
        }
    }
    flags = M2C_FIELD(pEm, u16 *, 0x21C);
    if (flags & 0x2000) {
        if ((pNearEnemy != 0) && (nearEnemyDist < 0x1770U)) {
            M2C_FIELD(pEm, s32 *, 4) = 0x101;
        }
        if ((u16) M2C_FIELD(pEm, u16 *, 0x21E) < 0xBB8U) {
            if (M2C_FIELD(pEm, u8 *, 6) == 5) {
                M2C_FIELD(pEm, u8 *, 6) = 6U;
            }
            if (M2C_FIELD(pEm, u8 *, 6) == 1) {
                M2C_FIELD(pEm, u8 *, 6) = 0U;
                M2C_FIELD(pEm, u16 *, 0x21C) &= 0xDFFF;
            }
        }
    } else {
        dist = M2C_FIELD(pEm, u16 *, 0x21E);
        if (dist < 0x1F40U) {
            if (dist >= 0x5DDU) {
                motion = 0xC01;
                if (turnDir == 0) {
                    motion = 0x101;
                }
                goto block_29;
            }
            if (dist >= 0x7D1U) {
                motion = 0xD01;
                if (turnDir == 0) {
                    motion = 0x201;
                }
                goto block_29;
            }
            goto block_24;
        }
        M2C_FIELD(pEm, u16 *, 0x21C) = (u16) (flags | 0x2000);
        M2C_FIELD(pEm, s16 *, 0x158) = 0;
        M2C_FIELD(pEm, u16 *, 0x21C) &= 0xEFFF;
block_24:
        if (((u16) M2C_FIELD(pEm, u16 *, 0x21E) < 0xC8U) && ((u8) M2C_FIELD(pEm, u8 *, 6) < 2U)) {
            M2C_FIELD(pEm, s32 *, 4) = 0x20001;
        }
        if ((u16) M2C_FIELD(pEm, u16 *, 0x21E) >= 0x191U) {
            if ((u8) M2C_FIELD(pEm, u8 *, 6) >= 2U) {
motion = 1;
block_29:
                M2C_FIELD(pEm, s32 *, 4) = motion;
            }
        }
    }
}
