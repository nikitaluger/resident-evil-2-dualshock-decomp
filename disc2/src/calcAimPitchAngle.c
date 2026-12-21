/* identical to func_80018D64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 atan12(s32 arg0);

/**
 * Computes an aim pitch angle from a horizontal distance and vertical delta.
 * Returns a default 90/270-degree angle when the vertical delta is zero.
 */
s16 calcAimPitchAngle(s16 horizontal, s16 vertical) {
    u32 baseSide;
    s32 scaledHorizontal;
    s32 negVertical;
    s32 quotient;
    s16 angle;
    u32 negatedAngle;

    if (((s32)horizontal & 0x80000000U) != 0) {
        baseSide = 0;
    } else {
        baseSide = 1;
    }
    angle = baseSide << 0xB | 0x400;
    negVertical = -(s32)vertical;
    if (negVertical != 0) {
        scaledHorizontal = (s32)horizontal << 0xC;
        quotient = scaledHorizontal / negVertical;
        quotient = atan12(quotient);
        angle = (s16)quotient;
        if (negVertical < 0) {
            negatedAngle = -angle;
            angle = negatedAngle;
        }
    }
    return angle;
}
