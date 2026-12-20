extern u8 WindowTileU[];
extern u8 WindowTileV[];
extern u8 WindowTileW[];
extern u8 WindowTileH[];
extern u8 gStatus[];
s32 getClut(s32, s32);

/**
 * Initializes the window-frame primitives for the status and file screens: fills the sprite tile array
 * at 0x80198C80 (12 tiles for the status window, 0x11 pairs for the file window) with colour, CLUT and
 * UV/size data from the WindowTile tables, fills the three background quads at 0x80198C00, and resets
 * the window frame position in the status work. drawWindowFrame adds these primitives to the display
 * list each frame.
 */
void initWindowFramePrims(s32 large) {
    s32 clut;
    s32 tableIndex;
    s32 tilesLeft;
    u8 *quadPrim;
    u8 *tilePrim;
    u8 *status;
    u8 *tileField;
    u8 *quadField;
    s32 quadsLeft;
    s32 pairCount;
    s32 tileLen;
    s32 tileCode;
    s32 grey;
    s32 quadLen;
    s32 quadCode;
    s32 quadR;
    s32 quadG;

    quadPrim = (u8 *)0x80198C00;
    tilePrim = (u8 *)0x80198C80;
    status = gStatus;
    clut = getClut(0, 0x1E4) & 0xFFFF;
    pairCount = 6;
    if (large != 0) {
        pairCount = 0x11;
    }
    tileLen = 4;
    tileCode = 0x64;
    grey = 0x80;
    tableIndex = pairCount * 4;
    do {
        tableIndex -= 4;
        tilesLeft = 2;
        tileField = tilePrim + 0xE;
        do {
            *(u8 *)(tileField - 0xB) = tileLen;
            *(u8 *)(tileField - 7) = tileCode;
            *(u8 *)(tileField - 0xA) = grey;
            *(u8 *)(tileField - 9) = grey;
            *(u8 *)(tileField - 8) = grey;
            *(u8 *)(tileField - 2) = WindowTileU[tableIndex];
            *(u8 *)(tileField - 1) = WindowTileV[tableIndex];
            tilePrim += 0x14;
            *(s16 *)(tileField + 2) = WindowTileW[tableIndex];
            tilesLeft -= 1;
            *(s16 *)(tileField + 4) = WindowTileH[tableIndex];
            *(s16 *)(tileField + 0) = clut;
            tileField += 0x14;
        } while (tilesLeft != 0);
    } while (tableIndex != 0);

    quadsLeft = 2;
    quadLen = 5;
    quadCode = 0x2A;
    quadR = 0x10;
    quadG = 0x40;
    quadField = quadPrim + 6;
    do {
        quadsLeft -= 1;
        *(u8 *)(quadField - 3) = quadLen;
        *(u8 *)(quadField + 1) = quadCode;
        *(u8 *)(quadField - 2) = quadR;
        *(u8 *)(quadField - 1) = quadG;
        *(u8 *)(quadField + 0) = quadR;
        quadField += 0x18;
    } while (quadsLeft != 0);

    *(s16 *)(status + 0x4C) = 7;
    *(s16 *)(status + 0x4E) = 0x4E;
}
