u32 getMatrixAxis(s32 *pM);
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC3;

typedef struct {
    u8 pad00[0x38];
    s32 x;       /* 0x38: world position */
    s32 y;       /* 0x3C */
    s32 z;       /* 0x40 */
    u8 pad44[0x32];
    s16 angle;   /* 0x76: facing angle, 12-bit */
    u8 pad78[8];
    s32 *matrix; /* 0x80: orientation matrix */
} Enemy;

extern SVECTOR g_baseDirection;
extern void *D_80010894[];

s32 getDirectionAngle(s32, s32, s32, s32);
void applyMatrixByDir(s16, s32 *, s32 *, s32 *);
u32 getMatrixAxis(s32 *);

/**
 * Turns an enemy's facing angle toward a target point, at most `step` units per
 * call.  It rotates the reference direction by the enemy's orientation matrix,
 * picks the dominant world axis, works out the signed angle between the enemy
 * and the target on that plane, and then adds or subtracts `step` unless the
 * target already lies within one step.
 */
void turnEnemyTowardTarget(Enemy *enemy, VEC3 *target, s16 step) {
    SVECTOR dir;
    s32 diff;
    u32 axis;
    s32 stepAngle;
    s32 wrapped;

    dir = g_baseDirection;
    applyMatrixByDir(enemy->angle, enemy->matrix, (s32 *)&dir, (s32 *)&dir);
    axis = getMatrixAxis(enemy->matrix);
    switch (axis) {
    case 0:
        diff = getDirectionAngle(enemy->x, enemy->z, target->x, target->z);
        diff -= getDirectionAngle(0, 0, dir.vx, dir.vz);
        break;
    case 1:
        diff = getDirectionAngle(enemy->x, enemy->z, target->x, target->z);
        diff = -diff;
        diff += getDirectionAngle(0, 0, dir.vx, dir.vz);
        break;
    case 2:
        diff = getDirectionAngle(enemy->z, enemy->y, target->z, target->y);
        diff -= getDirectionAngle(0, 0, dir.vz, dir.vy);
        break;
    case 3:
        diff = getDirectionAngle(enemy->z, enemy->y, target->z, target->y);
        diff = -diff;
        diff += getDirectionAngle(0, 0, dir.vz, dir.vy);
        break;
    case 4:
        diff = getDirectionAngle(enemy->y, enemy->x, target->y, target->x);
        diff -= getDirectionAngle(0, 0, dir.vy, dir.vx);
        break;
    case 5:
        diff = getDirectionAngle(enemy->y, enemy->x, target->y, target->x);
        diff = -diff;
        diff += getDirectionAngle(0, 0, dir.vy, dir.vx);
        break;
    }
    stepAngle = (s16)step;
    wrapped = (diff + stepAngle) & 0xFFF;
    if (wrapped < (stepAngle << 1)) {
        goto done;
    }
    if (wrapped < 0x801) {
        enemy->angle = enemy->angle + step;
    } else {
        enemy->angle = enemy->angle - step;
    }
done:
    ;
}
