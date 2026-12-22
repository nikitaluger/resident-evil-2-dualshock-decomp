/* identical to func_80086B38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80086768 (matched), with its names changed by decompdecomp */
/**
 * Clears count 32-bit words starting at dst to zero. Used by initInterruptEnv to wipe its work area;
 * count 0 does nothing.
 */
void zeroWordArray(s32 *dst, s32 count) {
    u8 frame[8];
    s32 index = count - 1;

    if (count != 0) {
        do {
            *dst = 0;
            index--;
            dst++;
        } while (index != -1);
    }
}
