typedef struct {
    u8 pad0[0xD];
    u8 Icursol_sub;
    u8 padE[0x14];
    s8 X1;
    s8 Y1;
    u8 pad24[6];
    u8 blink_timer1;
    u8 blink_sw1;
    u8 pad2C[8];
    s16 Itemlist_pos_x;
    s16 Itemlist_pos_y;
} STATUS;

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u16 w;
    u16 h;
    u8 u0;
    u8 v0;
    u16 clut;
} SPRT;

extern STATUS gStatus;
extern s16 gItemCursorSpriteOfs[][2];
extern u8 gCbufId[];
extern u8 D_800D6AD0[];
void addPrimToList(void *, void *);

/**
 * Draws the status-screen item-list cursor: advances the blink timer between its limits, offsets the
 * cursor from the selected item and sub-cursor position, and queues two blinking SPRT cells plus a
 * draw-mode primitive into the ordering table.
 */
void statusDrawItemCursor(u32 itemType) {
    SPRT *pSprt;
    u32 *pOt;
    STATUS *pStatus;
    s32 x;
    s32 y;
    u32 sprIdx;
    u32 blinkLevel;
    u32 cursorIdx;

    pSprt = (SPRT *) 0x8019BD00;
    sprIdx = 2;
    pOt = (u32 *) ((gCbufId[0] << 5) + (gCbufId - 0x23F0));
    pStatus = &gStatus;
    x = pStatus->Itemlist_pos_x + pStatus->X1;
    y = pStatus->Itemlist_pos_y + pStatus->Y1;
    itemType *= 3;
    if (pStatus->blink_sw1 != 0) {
        if (pStatus->blink_timer1 < 0x46) {
            pStatus->blink_sw1 = 0;
        }
        blinkLevel = pStatus->blink_timer1 - 3;
    } else {
        if (pStatus->blink_timer1 > 0x7C) {
            pStatus->blink_sw1 = 1;
        }
        blinkLevel = pStatus->blink_timer1 + 3;
    }
    { extern u8 D_800D5C1A; D_800D5C1A = blinkLevel; }
    cursorIdx = pStatus->Icursol_sub;
    if (cursorIdx == 10) {
        x += 0x28;
        y -= 0x26;
    } else {
        x += (cursorIdx & 1) * 0x28;
        y += (cursorIdx >> 1) * 0x1E;
    }
    if (gCbufId[0] != 0) {
        pSprt++;
    }
    do {
        sprIdx--;
        pSprt->x0 = gItemCursorSpriteOfs[sprIdx + itemType][0] + x;
        pSprt->y0 = gItemCursorSpriteOfs[sprIdx + itemType][1] + y;
        pSprt->r0 = pStatus->blink_timer1;
        pSprt->g0 = pStatus->blink_timer1;
        pSprt->b0 = pStatus->blink_timer1;
        addPrimToList(pOt, pSprt);
        pSprt += 2;
    } while (sprIdx != 0);
    addPrimToList(pOt, (void *) ((gCbufId[0] * 0xC) + D_800D6AD0));
}
