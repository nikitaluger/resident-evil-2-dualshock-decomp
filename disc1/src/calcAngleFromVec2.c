s32 atanFixed(s32 arg0);

/**
 * Computes a 12-bit fixed-point angle from a 2D vector (rxz horizontal, ry vertical): it divides rxz
 * by -ry, runs atanFixed on the ratio and negates the result when -ry is negative, using a 0x400 or
 * 0xC00 base when ry is zero, selected by the sign of rxz. Sibling of calcAngleFromVec (which shifts by
 * 0x800 instead); updateAimLimbTransform uses it for the X rotation angle of a decomposed aim vector.
 */
s16 calcAngleFromVec2(s16 rxz, s16 ry) {
    u32 xPositive;
    s32 x;
    s32 y;
    s32 z;
    s16 rot;
    u32 negRot;

    if (((s32)rxz & 0x80000000U) != 0) {
        xPositive = 0;
    } else {
        xPositive = 1;
    }
    rot = xPositive << 0xB | 0x400;
    y = -(s32)ry;
    if (y != 0) {
        x = (s32)rxz << 0xC;
        z = x / y;
        z = atanFixed(z);
        rot = (s16)z;
        if (y < 0) {
            negRot = -rot;
            rot = negRot;
        }
    }
    return rot;
}
