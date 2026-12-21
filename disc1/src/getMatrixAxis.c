struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR gUpVector;
void transformVecByYawMatrix(s32 arg0, s32 arg1, struct SVECTOR *arg2, struct SVECTOR *arg3);

/**
 * Rotates the reference up vector by the matrix's yaw and reports which world axis the result lies
 * along: 1 for -Y, 2/+X, 3/-X, 4/+Z, 5/-Z, or 0 when no axis dominates. Used to snap an actor's facing
 * to an axis.
 */
u32 getMatrixAxis(s32 *matrix) {
    struct SVECTOR axisVec;
    u32 axis;

    axisVec = gUpVector;
    transformVecByYawMatrix(0, (s32)matrix, &axisVec, &axisVec);
    axis = (axisVec.vy < -0x4000) ? 1 : 0;
    if (axisVec.vx > 0x4000) {
        axis = 2;
    }
    if (axisVec.vx < -0x4000) {
        axis = 3;
    }
    if (axisVec.vz > 0x4000) {
        axis = 4;
    }
    if (axisVec.vz < -0x4000) {
        axis = 5;
    }
    return axis;
}
