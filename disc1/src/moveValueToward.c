/**
 * Moves the integer pointed to by value toward target by step, clamping it to target when the move
 * would overshoot. Returns 1 when it clamped, 0 otherwise.
 */
s32 moveValueToward(s32 *value, s32 target, s16 step) {
    s32 oldValue;
    u32 signMask;

    oldValue = *value;
    signMask = (oldValue - target) & 0x80000000;

    if (signMask != 0) {
        *value = oldValue + step;
    } else {
        *value = oldValue - step;
    }

    signMask ^= (*value - target) & 0x80000000;
    if (signMask != 0) {
        *value = target;
        return 1;
    }
    return 0;
}
