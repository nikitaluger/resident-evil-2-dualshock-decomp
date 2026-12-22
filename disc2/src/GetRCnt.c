/* identical to func_80095900 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_rcntBase;

/**
 * Reads the current value of a PSX root counter (0-2) from the RCNT control table. Returns 0 for an
 * invalid counter spec.
 */
u16 GetRCnt(s32 spec) {
    s32 specMasked;
    specMasked = spec & 0xFFFF;
    if (specMasked >= 3) {
        return 0U;
    }
    specMasked <<= 4;
    specMasked += g_rcntBase + (spec & ~spec);
    return *(u16 *)specMasked;
}
