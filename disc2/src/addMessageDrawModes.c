/* identical to func_8003A92C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gDrawBufferId[];
extern s32 *gMessageWork;

void setDrawMode(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void addPrimitive(void *arg0, void *arg1);

/* Adds the message window's draw-mode packets to the ordering table for the current draw buffer, setting each packet's draw mode and texture window. */ void addMessageDrawModes(void) {
    s32 messageWork;
    s32 drawCount;
    u8 *drawBufferId;
    u8 *otBase;
    s32 drawOffset;
    s32 drawModeBase;
    s32 drawModeBase2;

    messageWork = (s32) gMessageWork;
    drawCount = 8;
    drawBufferId = gDrawBufferId;
    otBase = drawBufferId - 0x2394;
    drawOffset = 0x60;
    do {
        otBase -= 4;
        drawOffset -= 0xC;
        drawModeBase = (*drawBufferId * 0x60) + 0x19C0;
        setDrawMode((void *) (messageWork + drawModeBase + drawOffset), 0, 0, 0x85, 0);
        drawCount--;
        drawModeBase2 = (*drawBufferId * 0x60) + 0x19C0;
        addPrimitive((void *) ((*drawBufferId << 12) + (s32) otBase), (void *) (messageWork + drawModeBase2 + drawOffset));
    } while (drawCount != 0);
}
