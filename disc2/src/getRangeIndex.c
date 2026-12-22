/* identical to getRangeIndex in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Returns the index (0-3) of the range a value falls into, given three ascending limits: 0 below
 * limit0, 1 below limit1, 2 below limit2, otherwise 3.
 */
s32 getRangeIndex(u32 value, u32 limit0, u32 limit1, u32 limit2) {
    if (value < limit0) {
        return 0;
    }
    if (value < limit1) {
        return 1;
    }
    if (value < limit2) {
        return 2;
    }
    return 3;
}
