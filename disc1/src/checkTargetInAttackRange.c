typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x38];
    s32 Pos_x;
    u8 pad3C[4];
    s32 Pos_z;
} ENEMY_WORK;

s32 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
u32 SquareRoot0(u32 arg0);
void RotMatrix(SVECTOR *arg0, MATRIX *arg1);
void ApplyMatrixSV(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2);
void MulMatrix0(MATRIX *arg0, MATRIX *arg1, MATRIX *arg2);

/**
 * Tests whether a target point is inside an enemy's attack region. It computes the direction and
 * distance from the enemy to the aim point, builds a rotation basis, offsets the target by the
 * half-width on both sides, and returns 1 only when the transformed target falls in the same quadrant
 * on both axes.
 */
u32 checkTargetInAttackRange(ENEMY_WORK *enemy, VECTOR *target, s32 halfWidth, VECTOR *aim) {
    s32 dir;
    u32 dx;
    u32 dz;
    u32 dist;
    SVECTOR vec;
    MATRIX mtx;
    MATRIX mtx2;
    SVECTOR side0;
    SVECTOR side1;
    SVECTOR corner0;
    SVECTOR corner1;
    SVECTOR corner2;

    dir = (s16)getDirectionAngle((s16)enemy->Pos_x, (s16)enemy->Pos_z, (s16)aim->vx, (s16)aim->vz);
    dx = enemy->Pos_x - aim->vx;
    dz = enemy->Pos_z - aim->vz;
    dist = SquareRoot0(dx * dx + dz * dz);

    *(s32 *)&vec = dir << 16;
    vec.vz = 0;
    RotMatrix(&vec, &mtx);

    *(s32 *)&vec = dist;
    ApplyMatrixSV(&mtx, &vec, &side0);

    *(s32 *)&vec = 0;
    vec.vz = halfWidth;
    ApplyMatrixSV(&mtx, &vec, &side1);

    *(s32 *)&corner0 = target->vx - (enemy->Pos_x + side1.vx);
    corner0.vz = target->vz - (side1.vz + enemy->Pos_z);
    *(s32 *)&corner1 = target->vx - (enemy->Pos_x - side1.vx);
    corner1.vz = target->vz - (enemy->Pos_z - side1.vz);
    *(s32 *)&corner2 = target->vx - (corner0.vx + side0.vx);
    corner2.vz = target->vz - (corner0.vz + side0.vz);

    *(s32 *)&mtx.m[0][0] = side0.vx;
    mtx.m[0][2] = side0.vz;
    mtx.m[1][0] = side1.vx;
    *(s32 *)&mtx.m[1][1] = (u16)side1.vz << 16;

    mtx2.m[0][0] = corner0.vx;
    mtx2.m[0][1] = corner2.vx;
    *(s32 *)&mtx2.m[0][2] = corner1.vx;
    *(s32 *)&mtx2.m[1][1] = 0;
    mtx2.m[2][0] = corner0.vz;
    mtx2.m[2][1] = corner2.vz;
    mtx2.m[2][2] = corner1.vz;

    MulMatrix0(&mtx, &mtx2, &mtx);

    if ((mtx.m[0][0] & 0x8000) != (mtx.m[0][1] & 0x8000)
     && (mtx.m[1][0] & 0x8000) != (mtx.m[1][2] & 0x8000)) {
        return 1;
    }
    return 0;
}
