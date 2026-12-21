extern s16 D_800AC348[];
extern s16 gSinTable[];

/**
 * Return sin(angle) for a 12-bit angle (0..0xFFF) from the quarter-wave gSinTable, reflecting at the
 * quadrant boundaries 0x400/0x800/0xC00 and negating in the lower half. The third-quadrant read
 * through D_800AC348 is really gSinTable[angle - 0x800].
 */
s32 sinLookup(s32 angle) {
    if (angle < 0x801) {
        if (angle < 0x401) {
            return gSinTable[angle];
        }
        return gSinTable[0x800 - angle];
    }
    if (angle < 0xC01) {
        return -D_800AC348[angle];
    }
    return -gSinTable[0x1000 - angle];
}
