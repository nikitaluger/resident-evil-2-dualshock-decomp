/* identical to func_80058164 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gStatusScreenWork;
s32 attachLinePacket(u32 arg0, u32 arg1);
s32 scrollLineSprites(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void detachLinePacket(void);

/**
 * SCE command that scrolls 240 screen lines by the script-provided X/Y deltas using the status screen
 * line offset, then advances the script by 3 bytes.
 */
u32 sceScrollLines(u8 *pSce) {
    register s32 line;
    register s32 scrollX;
    register s32 scrollY;
    register s32 lineOffset;
    u8 *pData;

    pData = *(u8 **)(pSce + 0x1C);
    scrollX = *(s8 *)(pData + 1);
    scrollY = *(s8 *)(pData + 2);
    lineOffset = *(s16 *)(gStatusScreenWork + 0xA);
    attachLinePacket(0, 7);
    line = 0;
    while (line != 240) {
        scrollLineSprites(line, -scrollX, scrollY, lineOffset);
        line++;
    }
    detachLinePacket();
    *(u8 **)(pSce + 0x1C) = *(u8 **)(pSce + 0x1C) + 3;
    return 1;
}
