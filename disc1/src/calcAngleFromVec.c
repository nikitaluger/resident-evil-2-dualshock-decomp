s32 atanFixed(s32 arg0);

/**
 * Computes a 12-bit fixed-point angle from a 2D vector (rxz horizontal, ry
 * vertical): divides rxz by -ry, runs atanFixed on the ratio, and starts from a
 * 0x1400 or 0xC00 base when -ry is zero (selected by the sign of rxz), adding
 * 0x800 when -ry is negative. Sibling of calcAngleFromVec2; updateAimLimbTransform
 * uses it for one of the decomposed aim angles.
 */
s16 calcAngleFromVec(s16 rxz, s16 ry) {
    u32 xPositive;
    s32 x;
    s32 y;
    s32 z;
    s16 angle;

    if (((s32)rxz & 0x80000000U) != 0) {
        xPositive = 0;
    } else {
        xPositive = 1;
    }
    angle = xPositive * 0x800 + 0xC00;
    y = -(s32)ry;
    if (y != 0) {
        x = (s32)rxz << 0xC;
        z = x / y;
        z = atanFixed(z);
        angle = (s16)z;
        if (y < 0) {
            angle += 0x800;
        }
    }
    return angle;
}
