void clearMojiBuffer(void);
u16 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, u32 arg3, void *arg4);
void initMojiMode(void);
extern char gMojiDispPtr[];
extern char gMojiPrimBuf[];

/**
 * Initializes the moji (text) display GPU primitives: builds 16 DR_MODE pairs for the two font texture
 * pages, fills the large and small sprite primitive buffers with default headers/colors, then clears
 * moji work state and links the prims for the current draw buffer.
 */
void initMojiDisplay(void) {
    u16 tpage;
    s32 drModePairCount;
    s32 sprtCount;
    s32 sprt8Count;
    s8 *drMode;
    s8 *sprtBuf;
    s8 *sprt8Buf;

    drMode = (s8 *)gMojiDispPtr;
    drModePairCount = 0x10;
    do {
        tpage = getTPage(0, 0, 0x300, 0x100);
        initDrawModePrim(drMode, 0, 0, tpage, NULL);
        tpage = getTPage(0, 0, 0x340, 0x100);
        initDrawModePrim(drMode + 0xC, 0, 0, tpage, NULL);
        drMode += 0x18;
        drModePairCount--;
    } while (drModePairCount != 0);
    sprtBuf = (s8 *)gMojiPrimBuf;
    sprt8Buf = (s8 *)gMojiPrimBuf + 0x2800;
    sprtCount = 0x200;
    sprt8Count = 0x300;
    do {
        *(s32 *)(sprtBuf + 0) = 0x4000000;
        *(s32 *)(sprtBuf + 4) = 0x64808080;
        sprtBuf += 0x14;
        sprtCount--;
    } while (sprtCount != 0);
    do {
        *(s32 *)(sprt8Buf + 0) = 0x3000000;
        *(s32 *)(sprt8Buf + 4) = 0x74808080;
        sprt8Buf += 0x10;
        sprt8Count--;
    } while (sprt8Count != 0);
    clearMojiBuffer();
    initMojiMode();
}
