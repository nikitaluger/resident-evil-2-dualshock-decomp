s32 addPrimitive();
extern char g_statusWindowPiecePos[];
extern char D_800AAFE2[];
extern s16 D_800AAFEA;
extern s16 D_800AAFEE;
extern u8 gDrawBufferId[];
extern s16 D_800D5BF4;
extern s16 D_800D5BF6;
extern char D_800D6A10[];

/**
 * Draws the status-screen item window: a 210-pixel-wide dark backdrop plus a
 * border made of textured pieces (6 for the normal window, 17 for the larger
 * examine view), positions each piece from the piece-offset tables, and queues
 * everything in the current double buffer's ordering table.
 */
void drawStatusWindowFrame(s32 mode) {
    s32 savedMode;
    s32 baseX;
    s32 baseY;
    s32 bottom;
    s32 right;
    s32 height;
    s32 pieceOffset;
    void *prim;
    void *ot;
    void *frameXY;
    void *framePrim;
    s32 pieceCount;
    void *backdrop;

    savedMode = mode;
    backdrop = (void *)0x80198C00;
    framePrim = (void *)0x80198C80;
    pieceCount = 6;
    baseX = D_800D5BF4;
    baseY = D_800D5BF6;
    ot = &gDrawBufferId[(gDrawBufferId[0] << 5) - 0x23E0];
    if (mode != 0) {
        pieceCount = 0x11;
        height = 0x93;
        D_800AAFEE = 0x91;
        D_800AAFEA = 0x91;
    } else {
        height = 0x5A;
        D_800AAFEE = 0x55;
        D_800AAFEA = 0x55;
    }
    if (gDrawBufferId[0] != 0) {
        backdrop += 0x18;
        framePrim += 0x14;
    }
    frameXY = framePrim + 0xA;
    pieceOffset = pieceCount * 4;
    do {
        pieceOffset -= 4;
        pieceCount -= 1;
        prim = framePrim;
        *(s16 *)((s8 *)frameXY - 2) = (s16) (*(u16 *)(g_statusWindowPiecePos + pieceOffset) + baseX);
        *(s16 *)((s8 *)frameXY) = (s16) (*(u16 *)(D_800AAFE2 + pieceOffset) + baseY);
        addPrimitive(ot, prim);
        framePrim += 0x28;
        frameXY += 0x28;
    } while (pieceCount != 0);
    right = baseX + 0xD2;
    bottom = baseY + height;
    *(s16 *)((s8 *)backdrop + 8) = baseX;
    *(s16 *)((s8 *)backdrop + 0xA) = baseY;
    *(s16 *)((s8 *)backdrop + 0xC) = right;
    *(s16 *)((s8 *)backdrop + 0xE) = baseY;
    *(s16 *)((s8 *)backdrop + 0x10) = baseX;
    *(s16 *)((s8 *)backdrop + 0x12) = bottom;
    *(s16 *)((s8 *)backdrop + 0x14) = right;
    *(s16 *)((s8 *)backdrop + 0x16) = bottom;
    if (savedMode == 0) {
        addPrimitive(ot, backdrop);
    }
    addPrimitive(ot, (gDrawBufferId[0] * 0xC) + D_800D6A10);
}
