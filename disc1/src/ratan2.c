extern s16 atanTable[];

/**
 * Integer atan2: returns the angle of the vector (y, x) in 12-bit angle units (0x1000 = full turn),
 * using the s16 atan table for the ratio of the smaller to the larger magnitude and mirroring it by
 * quadrant (0x400 = quarter turn, 0x800 = half turn) from the sign flags.
 */
s32 ratan2(s32 y, s32 x) {
    s32 unused;
    s32 angle;
    s32 absY;
    s32 absX;
    s32 xNegative;
    s32 yNegative;
    s32 ratioYX;
    s32 ratioXY;

    absY = y;
    absX = x;
    xNegative = 0;
    yNegative = 0;
    if (absX < 0) {
        xNegative = 1;
        absX = -absX;
    }
    if (absY < 0) {
        yNegative = 1;
        absY = -absY;
    }
    if ((absX == 0) && (absY == 0)) {
        return 0;
    }
    if (absY < absX) {
        if (absY & 0x7FE00000) {
            ratioYX = absY / (absX >> 0xA);
        } else {
            ratioYX = (absY << 0xA) / absX;
        }
        angle = atanTable[ratioYX];
    } else {
        if (absX & 0x7FE00000) {
            ratioXY = absX / (absY >> 0xA);
        } else {
            ratioXY = (absX << 0xA) / absY;
        }
        angle = 0x400 - atanTable[ratioXY];
    }
    if (xNegative != 0) {
        angle = 0x800 - angle;
    }
    if (yNegative != 0) {
        angle = -angle;
    }
    return angle;
}
