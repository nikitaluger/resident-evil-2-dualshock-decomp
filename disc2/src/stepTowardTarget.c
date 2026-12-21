/* identical to stepTowardTarget in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

s16 getDirectionAngle(s32, s32, s32, s32);
void rotateVectorByDir(s16, s16 *, s16 *);

/**
 * Advances a point in the XZ plane toward a target by stepLength: a step vector of that length is
 * rotated to the direction from the point to the target and added to the point. If either coordinate
 * crosses the target, the point is snapped onto the target and 1 is returned; otherwise 0.
 */
s32 stepTowardTarget(Vec3 *point, Vec3 *target, s16 stepLength) {
    s16 step[3];
    s32 signChanged;

    step[0] = stepLength;
    step[2] = 0;
    step[1] = 0;
    signChanged = ((point->x - target->x) & 0x80000000) | (((point->z - target->z) & 0x80000000) >> 1);
    rotateVectorByDir(getDirectionAngle(point->x, point->z, target->x, target->z), step, step);
    point->x += step[0];
    point->z += step[2];
    signChanged ^= (point->x - target->x) & 0x80000000;
    signChanged ^= ((point->z - target->z) & 0x80000000) >> 1;
    if (signChanged != 0) {
        point->x = target->x;
        point->z = target->z;
        return 1;
    }
    return 0;
}
