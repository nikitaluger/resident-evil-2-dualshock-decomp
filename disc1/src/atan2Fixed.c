s32 atanFixed(s32 arg0);

/**
 * Fixed-point atan2: returns the 12-bit angle (0x1000 = full turn) of the vector (Vx, Vz),
 * quadrant-corrected from atanFixed(Vz / Vx). With Vx == 0 it returns the axis constant directly
 * (0x400 for +Z, 0xC00 otherwise).
 */
s16 atan2Fixed(s32 Vx, s32 Vz) {
    s32 angle;

    angle = 0x400;
    if (0 < Vz) {
        angle = 0xC00;
    }
    if (Vx != 0) {
        angle = atanFixed((Vz << 0xC) / Vx);
        return (((Vx < 0) ? 0x800 : 0x1000) - angle) & 0xFFF;
    }
    return angle;
}
