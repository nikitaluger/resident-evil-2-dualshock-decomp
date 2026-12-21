struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void moveImageRect(struct RECT *rect, u32 arg1, u32 arg2);
void DrawSync(s32 arg0);

/**
 * Draws one inventory item's icon: takes the 20x30 cell at (0x102A8,0x100) of the item-icon sheet and
 * moves it into the icon strip at x 0x2C0, offset by the item's column and row in a 3-wide grid, then
 * waits for the blit.
 */
void drawItemIcon(register u32 itemNo) {
    u32 dstX;
    u32 dstY;
    u32 x = 0x102A8;
    struct RECT rect;

    rect.x = x;
    rect.y = 0x100;
    rect.w = 0x14;
    dstX = (itemNo % 3) * 0x28;
    rect.h = 0x1E;
    dstY = 0x100 + 0x1E * (itemNo / 3);
    moveImageRect(&rect, 0x2C0 + ((dstX - 0x80) >> 1), dstY);
    DrawSync(0);
}
