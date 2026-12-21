typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    u32 tag;
    u32 pad[5];
} DR_MOVE;

typedef struct {
    u32 pad0;
    u32 pad1;
    u32 *pPrim_keep0;
    u32 *pOt;
    DR_MOVE Line_move[2][240];
} LINE_SCR;

extern u8 gCbufId;
extern LINE_SCR gLineScreen;

void buildMoveImagePrim(void *pMove, s16 *rect, s32 a, s32 b);

/**
 * Builds the sprite primitive for one horizontal line of a slide/wipe effect: it clips the line
 * against the 320-pixel screen, picks the destination Y from the line and copy offsets, then links the
 * primitive into the ordering table (negative copy offset) or appends it to the keep chain.
 */
void buildSlideLine(s32 lineNo, s32 slideOfs, s32 copyOfs, s32 drawOfs) {
    DR_MOVE *pMove;
    RECT lineRect;
    u32 drawY;
    u32 bufId;
    s32 srcLine;
    LINE_SCR *pLine;

    if (((slideOfs | copyOfs) != 0) && (slideOfs <= 0)) {
        pLine = &gLineScreen;
        drawY = lineNo + drawOfs;
        bufId = gCbufId;
        pMove = &gLineScreen.Line_move[bufId][lineNo];
        lineRect.x = -slideOfs;
        lineRect.w = slideOfs + 0x140;
        lineRect.h = 1;
        srcLine = lineNo + copyOfs;
        if (srcLine >= 240) {
            lineRect.y = drawOfs + 239;
        } else if (srcLine < 0) {
            lineRect.y = drawOfs;
        } else {
            lineRect.y = drawY + copyOfs;
        }
        buildMoveImagePrim(pMove, (s16 *)&lineRect, 0, drawY);
        if (copyOfs < 0) {
            pMove->tag = (pMove->tag & 0xFF000000) | (*pLine->pOt & 0xFFFFFF);
            *pLine->pOt = (*pLine->pOt & 0xFF000000) | ((u32)pMove & 0xFFFFFF);
            return;
        }
        *pLine->pPrim_keep0 = (*pLine->pPrim_keep0 & 0xFF000000) | ((u32)pMove & 0xFFFFFF);
        pLine->pPrim_keep0 = (u32 *)pMove;
    }
}
