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
    s32 posX;
    u8 pad3C[4];
    s32 posZ;
} ENEMY_WORK;

s32 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
u32 isqrt(u32 arg0);
void RotMatrix(SVECTOR *arg0, MATRIX *arg1);
void ApplyMatrix(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2);
void mulMatrix(MATRIX *arg0, MATRIX *arg1, MATRIX *arg2);

/**
 * Tests whether the target point pTarget lies inside the aiming wedge of
 * half-angle halfAngle around the direction from the actor to its aim point.
 * It builds a frame rotated to that direction, offsets the target by the wedge
 * edges and the aim vector, then checks the signs of the cross products of the
 * resulting matrix.  Returns 1 when the target is inside the wedge, else 0.
 */
u32 isTargetInAimCone(ENEMY_WORK *pActor, VECTOR *pTarget, s32 halfAngle, VECTOR *pAim) {
    s32 aimDir;
    u32 dx;
    u32 dz;
    u32 aimDist;
    SVECTOR angles;
    MATRIX frame;
    MATRIX rel;
    SVECTOR aimVec;
    SVECTOR sideVec;
    SVECTOR targetRelA;
    SVECTOR targetRelB;
    SVECTOR targetRelC;

    aimDir = (s16)getDirectionAngle((s16)pActor->posX, (s16)pActor->posZ, (s16)pAim->vx, (s16)pAim->vz);
    dx = pActor->posX - pAim->vx;
    dz = pActor->posZ - pAim->vz;
    aimDist = isqrt(dx * dx + dz * dz);

    *(s32 *)&angles = aimDir << 16;
    angles.vz = 0;
    RotMatrix(&angles, &frame);

    *(s32 *)&angles = aimDist;
    ApplyMatrix(&frame, &angles, &aimVec);

    *(s32 *)&angles = 0;
    angles.vz = halfAngle;
    ApplyMatrix(&frame, &angles, &sideVec);

    *(s32 *)&targetRelA = pTarget->vx - (pActor->posX + sideVec.vx);
    targetRelA.vz = pTarget->vz - (sideVec.vz + pActor->posZ);
    *(s32 *)&targetRelB = pTarget->vx - (pActor->posX - sideVec.vx);
    targetRelB.vz = pTarget->vz - (pActor->posZ - sideVec.vz);
    *(s32 *)&targetRelC = pTarget->vx - (targetRelA.vx + aimVec.vx);
    targetRelC.vz = pTarget->vz - (targetRelA.vz + aimVec.vz);

    *(s32 *)&frame.m[0][0] = aimVec.vx;
    frame.m[0][2] = aimVec.vz;
    frame.m[1][0] = sideVec.vx;
    *(s32 *)&frame.m[1][1] = (u16)sideVec.vz << 16;

    rel.m[0][0] = targetRelA.vx;
    rel.m[0][1] = targetRelC.vx;
    *(s32 *)&rel.m[0][2] = targetRelB.vx;
    *(s32 *)&rel.m[1][1] = 0;
    rel.m[2][0] = targetRelA.vz;
    rel.m[2][1] = targetRelC.vz;
    rel.m[2][2] = targetRelB.vz;

    mulMatrix(&frame, &rel, &frame);

    if ((frame.m[0][0] & 0x8000) != (frame.m[0][1] & 0x8000)
     && (frame.m[1][0] & 0x8000) != (frame.m[1][2] & 0x8000)) {
        return 1;
    }
    return 0;
}
