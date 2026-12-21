/* identical to clearItemIcon in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void moveImageRect(struct RECT *rect, u32 arg1, u32 arg2);
void prepareSpritePrimitive(s32 arg0);

/**
 * Clears one inventory item icon slot by copying a blank source rectangle to the slot's VRAM position.
 */
void clearItemIcon(register u32 slotIndex) {
    u32 dstX;
    u32 dstY;
    u32 srcX = 0x102A8;
    struct RECT rect;

    rect.x = srcX;
    rect.y = 0x100;
    rect.w = 0x14;
    dstX = (slotIndex % 3) * 0x28;
    rect.h = 0x1E;
    dstY = 0x100 + 0x1E * (slotIndex / 3);
    moveImageRect(&rect, 0x2C0 + ((dstX - 0x80) >> 1), dstY);
    prepareSpritePrimitive(0);
}
