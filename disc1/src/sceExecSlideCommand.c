extern u8 *gSlideWork;
s32 beginLineScreenOt(u32 arg0, u32 arg1);
s32 buildSlideLine(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void mergeSlideOtValue(void);

/**
 * Draws one frame of the slide/wipe transition: it reads a 3-byte command (horizontal slide offset,
 * vertical copy offset) from the SCE command stream, renders all 240 scanlines with buildSlideLine
 * using the vertical offset kept in gSlideWork, then advances the stream pointer and reports success.
 */
u32 sceExecSlideCommand(u8 *pSce) {
    register s32 line;
    register s32 slideOfs;
    register s32 copyOfs;
    register s32 drawOfs;
    u8 *pCmd;

    pCmd = *(u8 **)(pSce + 0x1C);
    slideOfs = *(s8 *)(pCmd + 1);
    copyOfs = *(s8 *)(pCmd + 2);
    drawOfs = *(s16 *)(gSlideWork + 0xA);
    beginLineScreenOt(0, 7);
    line = 0;
    while (line != 240) {
        buildSlideLine(line, -slideOfs, copyOfs, drawOfs);
        line++;
    }
    mergeSlideOtValue();
    *(u8 **)(pSce + 0x1C) = *(u8 **)(pSce + 0x1C) + 3;
    return 1;
}
