/* identical to func_80079B40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Computes a fixed-point exponential scale for a base value over an index, using repeated 0x103B
 * factor steps and linear interpolation for the remainder.
 */
u32 calcFixedExpScale(s32 base, u32 index) {
    s32 pad[2];
    s32 endVal;
    s32 i;
    s32 startVal;
    u32 factor;
    u32 steps;

    factor = 0x103B;
    startVal = base << 12;
    i = 0;
    steps = index >> 5;
    index &= 0x1F;
    endVal = base * factor;
    if (steps != 0) {
        do {
            startVal = base * factor;
            factor *= 0x103B;
            factor >>= 12;
            endVal = base * factor;
            i += 1;
        } while (i < (s32)steps);
    }
    return (u32)(startVal + (((u32)(endVal - startVal) >> 5) * index)) >> 12;
}
