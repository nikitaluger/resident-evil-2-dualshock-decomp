/* identical to appendSelectDrawModes in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_8003A92C (matched), with its names changed by decompdecomp */
extern u8 gDrawBufferId[];
extern s32 *g_selectMojiWork;

void setDrawMode(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void addPrimitive(void *arg0, void *arg1);

/* Adds the select screen's draw-mode packets to the ordering table for the current draw buffer, setting each packet's draw mode (code 0x9A) and texture window. */ void appendSelectDrawModes(void) {
    s32 selectWork;
    s32 drawCount;
    u8 *drawBufferId;
    u8 *otBase;
    s32 drawOffset;
    s32 drawModeBase;
    s32 drawModeBase2;

    selectWork = (s32) g_selectMojiWork;
    drawCount = 8;
    drawBufferId = gDrawBufferId;
    otBase = drawBufferId - 0x2394;
    drawOffset = 0x60;
    do {
        otBase -= 4;
        drawOffset -= 0xC;
        drawModeBase = (*drawBufferId * 0x60) + 0x9F8;
        setDrawMode((void *) (selectWork + drawModeBase + drawOffset), 0, 0, 0x9A, 0);
        drawCount--;
        drawModeBase2 = (*drawBufferId * 0x60) + 0x9F8;
        addPrimitive((void *) ((*drawBufferId << 12) + (s32) otBase), (void *) (selectWork + drawModeBase2 + drawOffset));
    } while (drawCount != 0);
}
