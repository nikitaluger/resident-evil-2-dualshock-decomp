/* identical to approachValue in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Moves *pValue one step toward target, in the direction it was already on, and snaps it exactly to
 * target when the step crosses it. Returns 1 when it snapped, 0 otherwise.
 */
s32 approachValue(s32 *pValue, s32 target, s16 step) {
    s32 oldValue;
    u32 side;

    oldValue = *pValue;
    side = (oldValue - target) & 0x80000000;

    if (side != 0) {
        *pValue = oldValue + step;
    } else {
        *pValue = oldValue - step;
    }

    side ^= (*pValue - target) & 0x80000000;
    if (side != 0) {
        *pValue = target;
        return 1;
    }
    return 0;
}
