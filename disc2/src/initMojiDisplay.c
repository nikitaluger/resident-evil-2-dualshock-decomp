/* identical to func_80031AF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void clearMojiBuffer(void);
u16 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setDrawMode(void *arg0, s32 arg1, s32 arg2, u32 arg3, void *arg4);
void setMojiDrawBuffer(void);
extern char gCharDisp[];
extern char gMojiSprtBuf[];

/**
 * Initialises the moji text display: builds the draw-mode packets for both display buffers, pre-fills
 * the SPRT and SPRT_8 packet templates with their fixed GPU code words, then clears the character
 * buffer and selects the draw buffer. Called once from initSystem.
 */
void initMojiDisplay(void) {
    u16 tpage;
    s32 drawModeCount;
    s32 sprtCount;
    s32 sprt8Count;
    s8 *pDrawMode;
    s8 *pSprt;
    s8 *pSprt8;

    pDrawMode = (s8 *)gCharDisp;
    drawModeCount = 0x10;
    do {
        tpage = getTPage(0, 0, 0x300, 0x100);
        setDrawMode(pDrawMode, 0, 0, tpage, NULL);
        tpage = getTPage(0, 0, 0x340, 0x100);
        setDrawMode(pDrawMode + 0xC, 0, 0, tpage, NULL);
        pDrawMode += 0x18;
        drawModeCount--;
    } while (drawModeCount != 0);
    pSprt = (s8 *)gMojiSprtBuf;
    pSprt8 = (s8 *)gMojiSprtBuf + 0x2800;
    sprtCount = 0x200;
    sprt8Count = 0x300;
    do {
        *(s32 *)(pSprt + 0) = 0x4000000;
        *(s32 *)(pSprt + 4) = 0x64808080;
        pSprt += 0x14;
        sprtCount--;
    } while (sprtCount != 0);
    do {
        *(s32 *)(pSprt8 + 0) = 0x3000000;
        *(s32 *)(pSprt8 + 4) = 0x74808080;
        pSprt8 += 0x10;
        sprt8Count--;
    } while (sprt8Count != 0);
    clearMojiBuffer();
    setMojiDrawBuffer();
}
