/* identical to func_80195940 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gDrawBufferId;
extern u8 g_titleTilePrims[];
extern s16 g_titleTileBrightness[];
extern s32 g_pOt0;

void addPrimitive(s32 arg0, void *arg1);
void setDrawMode(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/**
 * Draws the title screen's 2x2 tile sprites for the current draw buffer: copies the shared tile
 * brightness into the RGB fields of the two tiles in the buffer's column and, while the brightness is
 * positive, links them and their draw-mode packet into the ordering table.
 */
void drawTitleTiles(void) {
    u8 *tilePrims;
    s32 tileOffset;
    u8 *bottomPrim;
    u8 *topPrim;
    s16 *pBrightness;
    u8 color;
    u8 *bottomBase;

    tilePrims = g_titleTilePrims;
    tileOffset = gDrawBufferId;
    bottomBase = tilePrims + 0x20;
    bottomPrim = bottomBase;
    pBrightness = g_titleTileBrightness;
    color = *(u8 *)pBrightness;
    tileOffset *= 0x10;
    bottomPrim += tileOffset;
    topPrim = tilePrims + tileOffset;

    bottomPrim[4] = color;
    bottomPrim[5] = color;
    bottomPrim[6] = color;
    topPrim[4] = color;
    topPrim[5] = color;
    topPrim[6] = color;

    if (pBrightness[0] > 0) {
        u8 *drawMode;

        addPrimitive(g_pOt0 + 0x10, topPrim);
        addPrimitive(g_pOt0 + 0x10, bottomPrim);
        drawMode = (u8 *)pBrightness + 0xA;
        setDrawMode(drawMode + gDrawBufferId * 12, 0, 0, 0xC8, 0);
        addPrimitive(g_pOt0 + 0x10, drawMode + gDrawBufferId * 12);
    }
}
