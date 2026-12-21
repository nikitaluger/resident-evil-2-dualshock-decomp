/* identical to getDirectionAngle in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 atan12(s32, s16, s16, s16);              /* extern */

/**
 * Computes the 12-bit world angle from one XZ point to another, using atan12 with quadrant handling
 * for the RE2 movement/camera angle system.
 */
s32 getDirectionAngle(s16 fromX, s16 fromZ, s16 toX, s16 toZ) {
    s32 angle;
    s32 deltaZ;
    s32 deltaX;
    s32 result;
    s32 result2;

    deltaX = toX - fromX;
    deltaZ = toZ - fromZ;
    result = (deltaZ > 0) ? 0xC00 : 0x400;
    if (deltaX != 0) {
        angle = (s16) atan12((s32) (deltaZ << 0xC) / deltaX, fromZ, toX, toZ);
        result = (((deltaX < 0) ? 0x800 : 0x1000) - angle) & 0xFFF;
    }
    return result;
}



