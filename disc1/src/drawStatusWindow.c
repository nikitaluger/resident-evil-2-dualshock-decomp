s32 addPrimToList();
extern u16 statusWindowTileX[];
extern u16 statusWindowTileY[];
extern u8 gCbufId[];
extern s16 statusWindowX;
extern s16 statusWindowY;
extern u8 statusWindowModePrim[];

/**
 * Draws the small status-screen window: positions its 17 border tile primitives from the tile offset
 * table plus the window origin, fills the four corners of the background quad, and links the tiles,
 * the quad and the current buffer's draw-mode primitive into the ordering table.
 */
void drawStatusWindow(void) {
    s32 posX;
    s32 posY;
    s16 temp_v0;
    s16 temp_v1;
    s32 tileOfs;
    void *temp_a1;
    void *pOt;
    u8 *temp_x;
    register u8 *temp_v0p;
    u8 *pTileY;
    u8 *pTile;
    u8 *pQuad;

    pQuad = (u8 *)0x8019B200;
    pTile = (u8 *)0x8019B280;
    posX = statusWindowX;
    posY = statusWindowY;
    pOt = (void *)(((&gCbufId[0]) - 0x23E0) + (gCbufId[0] << 5));
    if (gCbufId[0] != 0) {
        pQuad = (u8 *)0x8019B218;
        pTile = (u8 *)0x8019B294;
    }
    pTileY = pTile + 0xA;
    tileOfs = 0x44;
    do {
        tileOfs -= 4;
        *(s16 *)(pTileY - 2) = (s16)(*(u16 *)((u8 *)statusWindowTileX + tileOfs) + posX);
        *(s16 *)(pTileY) = (s16)(*(u16 *)((u8 *)statusWindowTileY + tileOfs) + posY);
        addPrimToList(pOt, pTile);
        pTile += 0x28;
        pTileY += 0x28;
    } while (tileOfs != 0);
    *(s16 *)(pQuad + 8) = posX;
    *(s16 *)(pQuad + 0xA) = posY;
    *(s16 *)(pQuad + 0xC) = posX + 0xD4;
    *(s16 *)(pQuad + 0xE) = posY;
    *(s16 *)(pQuad + 0x10) = posX;
    *(s16 *)(pQuad + 0x12) = posY + 0x35;
    *(s16 *)(pQuad + 0x14) = posX + 0xD4;
    *(s16 *)(pQuad + 0x16) = posY + 0x35;
    addPrimToList(pOt, pQuad);
    addPrimToList(pOt, (gCbufId[0] * 0xC) + statusWindowModePrim);
}
