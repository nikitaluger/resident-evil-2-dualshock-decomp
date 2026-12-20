extern u8 gCbufId;
extern u8 gTitleTilePrims[];
extern s16 gTitleTileKido[];
extern s32 gOtWork;

void addPrimToList(s32 arg0, void *arg1);
void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/**
 * Updates the two title-screen TILE primitives for the current draw buffer with the tile brightness
 * (kido) colour. When the brightness is active, adds both tiles and a draw-mode primitive to the OT.
 */
void updateTitleTilePrims(void) {
    u8 *primBase;
    s32 bufOffset;
    u8 *tilePrimB;
    u8 *tilePrimA;
    s16 *tileKido;
    u8 shade;
    u8 *primBaseHigh;

    primBase = gTitleTilePrims;
    bufOffset = gCbufId;
    primBaseHigh = primBase + 0x20;
    tilePrimB = primBaseHigh;
    tileKido = gTitleTileKido;
    shade = *(u8 *)tileKido;
    bufOffset *= 0x10;
    tilePrimB += bufOffset;
    tilePrimA = primBase + bufOffset;

    tilePrimB[4] = shade;
    tilePrimB[5] = shade;
    tilePrimB[6] = shade;
    tilePrimA[4] = shade;
    tilePrimA[5] = shade;
    tilePrimA[6] = shade;

    if (tileKido[0] > 0) {
        u8 *drawMode;

        addPrimToList(gOtWork + 0x10, tilePrimA);
        addPrimToList(gOtWork + 0x10, tilePrimB);
        drawMode = (u8 *)tileKido + 0xA;
        initDrawModePrim(drawMode + gCbufId * 12, 0, 0, 0xC8, 0);
        addPrimToList(gOtWork + 0x10, drawMode + gCbufId * 12);
    }
}
