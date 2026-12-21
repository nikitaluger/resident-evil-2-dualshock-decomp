void mergeSlideOtValue(void);
void drawSlideWave(s32 arg0, s32 arg1);
void buildSlideLine(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void beginLineScreenOt(s32 arg0, s32 arg1);
extern u8 gSlideWaveSmall[];
extern u8 gSlideWaveLarge[];
extern s32 gGameStatusFlags;
extern struct { char pad[0xA]; s16 drawY; } *gSlideWork;
extern u8 gSlidePhase[];

/**
 * Advances the full-screen horizontal slide/wipe by one step and draws it. The
 * 4-bit phase selects a pair of offsets from one of the two wave tables (the
 * mode comes from the caller, which derives it from the status flags). Normally
 * it emits 240 line primitives with those offsets and closes the ordering-table
 * chain; when bit 2 of the status flags is set it hands the offsets to the
 * curved variant instead.
 */
void updateSlideEffect(u32 waveMode) {
    u32 tableIdx;
    s32 line;
    s32 slideOfs;
    s32 copyOfs;
    s32 drawY;

    gSlidePhase[0] = (gSlidePhase[0] + 1) & 0xF;
    tableIdx = gSlidePhase[0];
    tableIdx *= 2;

    if (waveMode == 1) {
        slideOfs = gSlideWaveSmall[tableIdx];
        copyOfs = gSlideWaveSmall[tableIdx + 1];
    } else {
        slideOfs = gSlideWaveLarge[tableIdx];
        copyOfs = gSlideWaveLarge[tableIdx + 1];
    }

    if (gGameStatusFlags & 2) {
        drawSlideWave(slideOfs, copyOfs);
        return;
    }

    drawY = gSlideWork->drawY;

    beginLineScreenOt(0, 7);

    line = 0;
    do {
        buildSlideLine(line, -slideOfs, copyOfs, drawY);
        line++;
    } while (line != 0xF0);
    mergeSlideOtValue();
}
