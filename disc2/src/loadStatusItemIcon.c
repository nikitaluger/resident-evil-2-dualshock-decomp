/** Builds a GPU sprite rectangle for a status screen item icon at the given set index, sets up the GPU primitive, and prepares the sprite for drawing. */
struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void setupGpuPrimitive(struct RECT *rect, u32 *data_addr);
void prepareSpritePrimitive(s32 arg0);

void loadStatusItemIcon(u32 setNo, u32 *dataAddr) {
    struct RECT rect;

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (s16)(((setNo % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (setNo / 3) * 0x1E + 0x100;
    setupGpuPrimitive(&rect, dataAddr);
    prepareSpritePrimitive(0);
}
