extern u8 gStatus[];
extern u8 EcgTileU[];
extern u8 EcgTileV[];
extern u8 EcgTileW[];
extern u8 EcgTileH[];

s32 getClut(s32, s32);

/**
 * Initialises the status-screen ECG primitives: four SPRT sprites for the
 * heart/condition icon (tile u/v/size from the EcgTile tables) and 64
 * semi-transparent LINE_F2 segments for the trace, then resets the ECG
 * animation state and status-window origin in gStatus.
 */
void initEcgPrims(void) {
    SprtPrim *sprite;
    LineF2Prim *line;
    StatusEcgView *status;
    s32 clut;
    s32 tileIndex;
    s32 spriteIndex;
    s32 lineIndex;
    s32 spriteLen;
    s32 spriteCode;
    s32 tint;

    sprite = ECG_SPRITE_PRIMS;
    line = ECG_LINE_PRIMS;
    status = (StatusEcgView *)gStatus;
    clut = getClut(0, 0x1E4) & 0xFFFF;
    spriteLen = 4;
    spriteCode = 0x66;
    tint = 0x80;
    tileIndex = 8;
    do {
        tileIndex -= 4;
        for (spriteIndex = 2; spriteIndex != 0; spriteIndex--) {
            sprite->tag[3] = spriteLen;
            sprite->code = spriteCode;
            sprite->r0 = tint;
            sprite->g0 = tint;
            sprite->b0 = tint;
            sprite->u0 = EcgTileU[tileIndex];
            sprite->v0 = EcgTileV[tileIndex];
            sprite->w = EcgTileW[tileIndex];
            sprite->h = EcgTileH[tileIndex];
            sprite->clut = clut;
            sprite++;
        }
    } while (tileIndex != 0);
    for (lineIndex = 0x40; lineIndex != 0; lineIndex--) {
        line->tag[3] = 3;
        line->code = 0x42;
        line->r0 = 0x80;
        line->g0 = 0x80;
        line->b0 = 0x80;
        line++;
    }
    status->healX = 0xA;
    status->cureY = 0x46;
    status->statusPosX = 0x3A;
    status->ecgX = 0;
    status->ecgReturn = 0;
    status->recoverType = 0;
    status->statusPosY = 0x1D;
}
