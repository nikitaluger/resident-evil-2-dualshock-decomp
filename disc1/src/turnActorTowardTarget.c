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
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad44[0x32];
    s16 heading;
    u8 pad78[8];
    s32 *matrix;
} Actor;

extern SVECTOR gForwardProbe;

s32 getDirectionAngle(s32, s32, s32, s32);
void transformVecByYawMatrix(s16, s32 *, s32 *, s32 *);
u32 getMatrixAxis(s32 *);

/**
 * Turns an actor's heading toward a target point: reads the actor's world facing
 * vector, computes the signed angle to the target in the plane of the dominant
 * facing axis, and steps the heading by stepAngle when the remaining difference is
 * within half a turn. Angles are 12-bit (0x1000 = full turn).
 */
void turnActorTowardTarget(Actor *actor, VEC3 *targetPos, s16 stepAngle) {
    SVECTOR facingVec;
    s32 angleDelta;
    u32 axis;
    s32 step;
    s32 wrapAngle;

    facingVec = gForwardProbe;
    transformVecByYawMatrix(actor->heading, actor->matrix, (s32 *)&facingVec, (s32 *)&facingVec);
    axis = getMatrixAxis(actor->matrix);
    switch (axis) {
    case 0:
        angleDelta = getDirectionAngle(actor->posX, actor->posZ, targetPos->x, targetPos->z);
        angleDelta -= getDirectionAngle(0, 0, facingVec.vx, facingVec.vz);
        break;
    case 1:
        angleDelta = getDirectionAngle(actor->posX, actor->posZ, targetPos->x, targetPos->z);
        angleDelta = -angleDelta;
        angleDelta += getDirectionAngle(0, 0, facingVec.vx, facingVec.vz);
        break;
    case 2:
        angleDelta = getDirectionAngle(actor->posZ, actor->posY, targetPos->z, targetPos->y);
        angleDelta -= getDirectionAngle(0, 0, facingVec.vz, facingVec.vy);
        break;
    case 3:
        angleDelta = getDirectionAngle(actor->posZ, actor->posY, targetPos->z, targetPos->y);
        angleDelta = -angleDelta;
        angleDelta += getDirectionAngle(0, 0, facingVec.vz, facingVec.vy);
        break;
    case 4:
        angleDelta = getDirectionAngle(actor->posY, actor->posX, targetPos->y, targetPos->x);
        angleDelta -= getDirectionAngle(0, 0, facingVec.vy, facingVec.vx);
        break;
    case 5:
        angleDelta = getDirectionAngle(actor->posY, actor->posX, targetPos->y, targetPos->x);
        angleDelta = -angleDelta;
        angleDelta += getDirectionAngle(0, 0, facingVec.vy, facingVec.vx);
        break;
    }
    step = (s16)stepAngle;
    wrapAngle = (angleDelta + step) & 0xFFF;
    if (wrapAngle < (step << 1)) {
        goto done;
    }
    if (wrapAngle < 0x801) {
        actor->heading = actor->heading + stepAngle;
    } else {
        actor->heading = actor->heading - stepAngle;
    }
done:
    ;
}
