typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

s16 getDirectionAngle(s32, s32, s32, s32);
void Rot_vector(s16, s16 *, s16 *);

/**
 * Moves a point's x/z position toward a target by rotating a step vector of the given angle into the
 * direction of the target. If the step crosses the target (the sign of either axis delta flips) it
 * snaps to the target and returns 1, otherwise it returns 0.
 */
s32 moveTowardPoint(Vec3 *pos, Vec3 *target, s16 angle) {
    s16 step[3];
    s32 signMask;

    step[0] = angle;
    step[2] = 0;
    step[1] = 0;
    signMask = ((pos->x - target->x) & 0x80000000) | (((pos->z - target->z) & 0x80000000) >> 1);
    Rot_vector(getDirectionAngle(pos->x, pos->z, target->x, target->z), step, step);
    pos->x += step[0];
    pos->z += step[2];
    signMask ^= (pos->x - target->x) & 0x80000000;
    signMask ^= ((pos->z - target->z) & 0x80000000) >> 1;
    if (signMask != 0) {
        pos->x = target->x;
        pos->z = target->z;
        return 1;
    }
    return 0;
}
