/**
 * Wave-scrolls the status text lines. Advances the shared wave phase once per
 * frame (kept in gLineScreenScratch[2]), then walks the 240 screen lines of the current
 * draw buffer: each line is slid horizontally by a sine-table value and offset
 * vertically by copyOfs plus the wave, and its packet is linked into the
 * ordering table. slideOfs is the horizontal scroll amount, copyOfs the base
 * source-line offset, and gStatusScreenWork + 0xA the destination line base.
 */
extern s8 gStatusLineSinTable[];
extern s32 gStatusLineWaveScale;
extern s32 gStatusLineWaveStep;
extern s32 gStatusLineWaveSpeed;
extern u8 *gStatusScreenWork;
extern u8 gLineScreenScratch[];
void detachLinePacket(void);
s32 scrollLineSprites(s32 lineNo, s32 slideOfs, s32 copyOfs, s32 drawOfs);
s32 attachLinePacket(s32 otNo, s32 prio);

void scrollLineScreenWave(s32 slideOfs, s32 copyOfs) {
    s32 drawOfs;
    s32 line;
    s32 waveIndex;
    u8 phase;

    phase = gLineScreenScratch[2] + gStatusLineWaveSpeed;
    gLineScreenScratch[2] = phase;
    drawOfs = *(s16 *)(gStatusScreenWork + 0xA);
    waveIndex = phase & 0xFF;
    attachLinePacket(0, 7);
    line = 0;
    do {
        waveIndex = (waveIndex + gStatusLineWaveStep) & 0xFF;
        scrollLineSprites(line, -slideOfs, (gStatusLineSinTable[waveIndex] / gStatusLineWaveScale) + copyOfs, drawOfs);
        line += 1;
    } while (line != 0xF0);
    detachLinePacket();
}
