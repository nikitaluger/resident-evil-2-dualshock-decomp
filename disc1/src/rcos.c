/* 12-bit (4096 steps per turn) signed sine table: 0x400 entries for 0..90 degrees;
 * the other quadrants are read with negated indices and signs. */
extern s16 gSinTable[];

/**
 * Cosine of a 12-bit angle (4096 steps per turn): folds the angle to its
 * magnitude in 0..0xFFF, then reads the quarter sine table with the index and
 * sign of the matching quadrant (cos a = sin(0x400 - a)).
 */
s32 rcos(s32 angle) {
    s32 phase = angle;

    if (phase < 0) {
        phase = -phase;
    }
    phase &= 0xFFF;
    if (phase < 0x801) {
        if (phase < 0x401) {
            return gSinTable[0x400 - phase];
        }
        return -gSinTable[phase - 0x400];
    }
    if (phase < 0xC01) {
        return -gSinTable[0xC00 - phase];
    }
    return gSinTable[phase - 0xC00];
}
