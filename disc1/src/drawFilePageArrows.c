void addPrimToList(void *, void *);
extern u8 gCbufId[];
extern u8 gStatus_Sub_rtn1;
extern u8 gStatusWinPosX[];
extern u8 gStatusPrimBuf;

/**
 * Positions the two page-flip arrow quads of the file/book screen and appends them to the ordering
 * table. Each quad's XY is the status window origin plus a fixed offset, its U coordinate picks the
 * idle or active arrow cell depending on the status sub-routine state, and the draw mode for the
 * current buffer is queued last.
 */
void drawFilePageArrows(void) {
    s32 phase;
    s32 xOffset;
    s8 uActive;
    s8 uIdle;
    void *ot;
    void *vert;
    void *prim;
    s32 vCoord;
    u8 *pos;

    prim = (void *)0x8019C000;
    phase = 2;
    ot = (gCbufId[0] << 5) + (gCbufId - 0x23E4);
    if (gCbufId[0] != 0) {
        prim = (void *)0x8019C014;
    }
    vCoord = 0x88;
    pos = gStatusWinPosX;
    vert = (void *)((s8 *)prim + 0xA);
    xOffset = 0x187;
    uIdle = 0x38;
    uActive = 0x30;
    do {
        xOffset -= 0xBA;
        uIdle -= 0x10;
        phase -= 1;
        uActive -= 0x10;
        if (gStatus_Sub_rtn1 == (phase + 4)) {
            *(s8 *)((s8 *)vert + 2) = uActive;
            *(s8 *)((s8 *)vert + 3) = vCoord;
        } else {
            *(s8 *)((s8 *)vert + 2) = uIdle;
            *(s8 *)((s8 *)vert + 3) = vCoord;
        }
        *(s16 *)((s8 *)vert - 2) = (s16) ((*(u16 *)pos + xOffset) - 0xA);
        *(s16 *)((s8 *)vert + 0) = (s16) (*(u16 *)(pos + 2) + 0x36);
        addPrimToList(ot, prim);
        prim += 0x28;
        vert = (void *)((s8 *)vert + 0x28);
    } while (phase != 0);
    addPrimToList(ot, (void *)((gCbufId[0] * 0xC) + (s32)&gStatusPrimBuf));
}
