extern s8 gSlideSineTable[];
extern s32 gSlideAmpDiv;
extern s32 gSlideLineStep;
extern s32 gSlideFrameStep;
extern u8 *gSlideWork;
extern u8 gLineScreen[];
void mergeSlideOtValue(void);
s32 buildSlideLine(s32 lineNo, s32 slideOfs, s32 copyOfs, s32 drawOfs);
s32 beginLineScreenOt(s32 otNo, s32 prio);

/**
 * Draws one step of the full-screen horizontal slide/wipe in its sine-wave variant: advances the
 * shared phase counter, then for each of the 240 scanlines looks up the sine offset and builds that
 * line's primitive, finally closing the ordering-table chain.
 */
void drawSlideWave(s32 slideOfs, s32 copyOfs) {
    s32 drawY;
    s32 line;
    s32 sineIdx;
    u8 phase;

    phase = gLineScreen[2] + gSlideFrameStep;
    gLineScreen[2] = phase;
    drawY = *(s16 *)(gSlideWork + 0xA);
    sineIdx = phase & 0xFF;
    beginLineScreenOt(0, 7);
    line = 0;
    do {
        sineIdx = (sineIdx + gSlideLineStep) & 0xFF;
        buildSlideLine(line, -slideOfs, (gSlideSineTable[sineIdx] / gSlideAmpDiv) + copyOfs, drawY);
        line += 1;
    } while (line != 0xF0);
    mergeSlideOtValue();
}
