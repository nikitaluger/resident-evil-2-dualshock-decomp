/* identical to func_80047030 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 atan12(s32 arg0);

/**
 * Returns a 12-bit fixed-point angle (0..0xFFF) for the 2D vector (x, z), using atan12 with quadrant
 * adjustment and axis fallbacks.
 */
s16 ratan2Fixed(s32 x, s32 z) {
    s32 angle;

    angle = 0x400;
    if (0 < z) {
        angle = 0xC00;
    }
    if (x != 0) {
        angle = atan12((z << 0xC) / x);
        return (((x < 0) ? 0x800 : 0x1000) - angle) & 0xFFF;
    }
    return angle;
}
