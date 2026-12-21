/* identical to calcAimTiltAngle in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 atan12(s32 arg0);

/**
 * Computes an aim tilt angle from a horizontal distance and vertical delta, returning a default
 * 270/450-degree angle when the vertical delta is zero.
 */
s16 calcAimTiltAngle(s16 horizontal, s16 vertical) {
    u32 baseSide;
    s32 scaledHorizontal;
    s32 negVertical;
    s32 quotient;
    s16 angle;

    if (((s32)horizontal & 0x80000000U) != 0) {
        baseSide = 0;
    } else {
        baseSide = 1;
    }
    angle = baseSide * 0x800 + 0xC00;
    negVertical = -(s32)vertical;
    if (negVertical != 0) {
        scaledHorizontal = (s32)horizontal << 0xC;
        quotient = scaledHorizontal / negVertical;
        quotient = atan12(quotient);
        angle = (s16)quotient;
        if (negVertical < 0) {
            angle += 0x800;
        }
    }
    return angle;
}
