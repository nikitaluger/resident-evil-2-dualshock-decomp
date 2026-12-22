/* identical to func_8009599C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_rcntBase;

/**
 * Resets a PSX root counter's current value to zero. Returns 1 on success, or 0 if the counter index
 * is out of range (valid range 0-2).
 */
s32 ResetRCnt(s32 counterId) {
    s32 counter;

    counter = counterId & 0xFFFF;
    if (counter >= 3) {
        return 0;
    }
    *(s16 *)((counter * 0x10) + g_rcntBase) = 0;
    return 1;
}
