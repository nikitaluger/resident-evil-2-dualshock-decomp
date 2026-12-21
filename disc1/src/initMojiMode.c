void addPrimToList(void *arg0, void *arg1);
extern u8 gCbufId[];
extern char gMojiDispPtr[];
extern void *gMojiSprt[];
extern void *gMojiSprt8;

/**
 * Links the moji text-display DR_MODE primitives into the current ordering table for the active draw
 * buffer, then updates the active SPRT buffer pointers for 16-pixel and 8-pixel glyph primitives.
 */
void initMojiMode(void) {
    u32 i;
    s8 *drMode;
    s8 *ot;
    void **sprtPtr;
    u8 *sprtBase;
    u8 cbufId;
    int offset;

    i = 8;
    drMode = (s8 *)gMojiDispPtr + gCbufId[0] * 0xC0;
    ot = (s8 *)(gCbufId - 0x23F8) + gCbufId[0] * 0x20;
    do {
        addPrimToList(ot, drMode);
        addPrimToList(ot, drMode + 0xC);
        drMode += 0x18;
        i--;
        ot += 4;
    } while (i != 0);
    sprtPtr = gMojiSprt;
    cbufId = gCbufId[0];
    offset = cbufId * 0x1400;
    sprtBase = (u8 *)sprtPtr - 0x5800;
    sprtPtr[0] = (void *)(sprtBase + offset);
    gMojiSprt8 = (void *)((u8 *)gMojiSprt - 0x3000 + cbufId * 0x1800);
}
