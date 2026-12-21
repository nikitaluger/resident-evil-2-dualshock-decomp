struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
struct VECTOR {
    s32 vx;
    s32 vy;
    s32 vz;
};
u32 SquareRoot0(s32 arg0);
void ApplyMatrix(s32 *arg0, struct SVECTOR *arg1, struct VECTOR *arg2);

/**
 * Transforms a local point through a matrix, adds the matrix translation, and
 * returns whether the result lies within range of center on the XZ plane.
 * The local point is offset when given, otherwise the matrix origin.
 */
s32 checkPointWithinXZRange(s32 *matrix, s32 *center, u32 range, struct SVECTOR *offset) {
    s32 dz;
    u32 distance;
    s32 dx;
    struct SVECTOR localPos;
    struct VECTOR worldPos;

    if (offset == NULL) {
        *(s32 *)&localPos.vx = 0;
        localPos.vz = 0;
    } else {
        *(s32 *)&localPos.vx = *(s32 *)&offset->vx;
        localPos.vz = offset->vz;
    }
    ApplyMatrix(matrix, &localPos, &worldPos);
    worldPos.vx += matrix[5];
    worldPos.vy += matrix[6];
    worldPos.vz += matrix[7];
    dx = worldPos.vx - center[0];
    dz = worldPos.vz - center[2];
    distance = SquareRoot0(dx * dx + dz * dz);
    return distance < range;
}
