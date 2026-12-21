/* identical to moveItemIcon in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void moveImageRect(struct RECT *rect, u32 arg1, u32 arg2);
void prepareSpritePrimitive(s32 arg0);

/**
 * Copies an inventory item icon from one slot position to another by moving its sprite rectangle on
 * the GPU, then refreshes the sprite primitive.
 */
void moveItemIcon(register u32 srcSlot, register u32 dstSlot) {
    struct RECT rect;

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (s16)(((srcSlot % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (srcSlot / 3) * 0x1E + 0x100;
    {
        u32 dstX = (dstSlot % 3) * 0x28;
        u32 dstY = 0x100 + 0x1E * (dstSlot / 3);
        moveImageRect(&rect, 0x2C0 + ((dstX - 0x80) >> 1), dstY);
    }
    prepareSpritePrimitive(0);
}
