/* Builds the GPU image-load primitive for a texture page rectangle and
 * returns the texture page attribute word for it. */
s32 setupGpuPrimitive(RectS16 *rect, u32 *pix);
u16 getTPage(s32 tp, s32 abr, s32 x, s32 y);

u16 loadTPage(u32 *pix, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h) {
    RectS16 rect;
    rect.x = x;
    rect.y = y;
    rect.h = h;
    switch (tp) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }
    setupGpuPrimitive(&rect, pix);
    return getTPage(tp, abr, x, y);
}
