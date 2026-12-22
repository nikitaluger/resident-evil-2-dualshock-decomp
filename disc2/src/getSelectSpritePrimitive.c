/* identical to func_80092F84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 parseTimHeader(s32, s32);                        /* extern */
extern s32 gTimDataCursor;

/**
 * Parses the TIM image at the texture-load cursor into the caller's five-word info block and advances
 * the cursor past it. Returns the info block on success, or 0 when the TIM header is invalid.
 */
s32 getSelectSpritePrimitive(s32 timInfo) {
    s32 timWords;

    timWords = parseTimHeader(gTimDataCursor, timInfo);
    if (timWords == -1) {
        return 0;
    }
    gTimDataCursor += timWords * 4;
    return timInfo;
}
