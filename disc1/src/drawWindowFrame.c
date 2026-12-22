s32 addPrimToList();
extern char gWindowFrameTilePos[];
extern char D_800AB026[];
extern s16 D_800AB02E;
extern s16 D_800AB032;
extern u8 gCbufId[];
extern s16 gStatusWinPosX;
extern s16 gStatusWinPosY;
extern char D_800D6A58[];

/**
 * Draws a window frame for the item/status screen: a row of border tiles positioned from the tile
 * offset tables, a background quad (added only for the small window), and the draw-mode primitive for
 * the current buffer. arg0 selects the large window layout.
 */
void drawWindowFrame(s32 large) {
    s32 largeFlag;
    s32 posX;
    s32 posY;
    s32 y1;
    s32 x1;
    s32 height;
    s32 tblOfs;
    void *pTilePrim;
    void *pOt;
    void *pTileY;
    void *pTile;
    s32 tileCount;
    void *pQuad;

    largeFlag = large;
    pQuad = (void *)0x80198C00;
    pTile = (void *)0x80198C80;
    tileCount = 6;
    posX = gStatusWinPosX;
    posY = gStatusWinPosY;
    pOt = &gCbufId[(gCbufId[0] << 5) - 0x23E0];
    if (large != 0) {
        tileCount = 0x11;
        height = 0x93;
        D_800AB032 = 0x91;
        D_800AB02E = 0x91;
    } else {
        height = 0x5A;
        D_800AB032 = 0x55;
        D_800AB02E = 0x55;
    }
    if (gCbufId[0] != 0) {
        pQuad += 0x18;
        pTile += 0x14;
    }
    pTileY = pTile + 0xA;
    tblOfs = tileCount * 4;
    do {
        tblOfs -= 4;
        tileCount -= 1;
        pTilePrim = pTile;
        *(s16 *)((s8 *)pTileY - 2) = (s16) (*(u16 *)(gWindowFrameTilePos + tblOfs) + posX);
        *(s16 *)((s8 *)pTileY) = (s16) (*(u16 *)(D_800AB026 + tblOfs) + posY);
        addPrimToList(pOt, pTilePrim);
        pTile += 0x28;
        pTileY += 0x28;
    } while (tileCount != 0);
    x1 = posX + 0xD2;
    y1 = posY + height;
    *(s16 *)((s8 *)pQuad + 8) = posX;
    *(s16 *)((s8 *)pQuad + 0xA) = posY;
    *(s16 *)((s8 *)pQuad + 0xC) = x1;
    *(s16 *)((s8 *)pQuad + 0xE) = posY;
    *(s16 *)((s8 *)pQuad + 0x10) = posX;
    *(s16 *)((s8 *)pQuad + 0x12) = y1;
    *(s16 *)((s8 *)pQuad + 0x14) = x1;
    *(s16 *)((s8 *)pQuad + 0x16) = y1;
    if (largeFlag == 0) {
        addPrimToList(pOt, pQuad);
    }
    addPrimToList(pOt, (gCbufId[0] * 0xC) + D_800D6A58);
}
