/* identical to func_80031BF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void addPrimitive(void *arg0, void *arg1);
extern u8 gDrawBufferId[];
extern char gCharDisp[];
extern void *gMojiSprtPtr[];
extern void *gMojiSprt8Ptr;

/**
 * Selects the active draw-buffer pointers for character (moji) rendering and links the per-buffer
 * draw-mode packets into the ordering table.
 */
void setMojiDrawBuffer(void) {
    u32 i;
    s8 *drawMode;
    s8 *otEntry;
    void **sprtPtrBase;
    u8 *sprtBase;
    u8 id;
    int bufferOffset;

    i = 8;
    drawMode = (s8 *)gCharDisp + gDrawBufferId[0] * 0xC0;
    otEntry = (s8 *)(gDrawBufferId - 0x23F8) + gDrawBufferId[0] * 0x20;
    do {
        addPrimitive(otEntry, drawMode);
        addPrimitive(otEntry, drawMode + 0xC);
        drawMode += 0x18;
        i--;
        otEntry += 4;
    } while (i != 0);
    sprtPtrBase = gMojiSprtPtr;
    id = gDrawBufferId[0];
    bufferOffset = id * 0x1400;
    sprtBase = (u8 *)sprtPtrBase - 0x5800;
    sprtPtrBase[0] = (void *)(sprtBase + bufferOffset);
    gMojiSprt8Ptr = (void *)((u8 *)gMojiSprtPtr - 0x3000 + id * 0x1800);
}
