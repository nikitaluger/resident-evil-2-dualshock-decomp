/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 atanFixed(s32, s16, s16, s16);              /* extern */

/**
 * Returns the 12-bit (4096 steps per full turn) angle from point (x1,y1) to point (x2,y2): it uses
 * atanFixed on dy/dx when dx is non-zero and a quadrant constant (90 or 270 degrees) when the points
 * share an X coordinate.
 */
s32 getDirectionAngle(s16 x1, s16 y1, s16 x2, s16 y2) {
    s32 atanValue;
    s32 dy;
    s32 dx;
    s32 angle;
    s32 var_v0_2;

    dx = x2 - x1;
    dy = y2 - y1;
    angle = (dy > 0) ? 0xC00 : 0x400;
    if (dx != 0) {
        atanValue = (s16) atanFixed((s32) (dy << 0xC) / dx, y1, x2, y2);
        angle = (((dx < 0) ? 0x800 : 0x1000) - atanValue) & 0xFFF;
    }
    return angle;
}



