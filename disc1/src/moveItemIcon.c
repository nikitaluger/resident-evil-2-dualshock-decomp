struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void moveImageRect(struct RECT *rect, u32 arg1, u32 arg2);
void DrawSync(s32 arg0);

/**
 * Redraws one inventory item icon: builds the 20x30 icon rectangle for the source grid slot and
 * blits it to the destination slot's screen position, then waits for the GPU to finish.
 */
void moveItemIcon(register u32 srcSlot, register u32 dstSlot) {
    struct RECT iconRect;

    iconRect.w = 0x14;
    iconRect.h = 0x1E;
    iconRect.x = (s16)(((srcSlot % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    iconRect.y = (srcSlot / 3) * 0x1E + 0x100;
    {
        u32 dstX = (dstSlot % 3) * 0x28;
        u32 dstY = 0x100 + 0x1E * (dstSlot / 3);
        moveImageRect(&iconRect, 0x2C0 + ((dstX - 0x80) >> 1), dstY);
    }
    DrawSync(0);
}
