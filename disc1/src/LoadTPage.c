typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT_LP;

s32 LoadImage(RECT_LP *rect, u32 *pix);
u16 getTPage(s32 tp, s32 abr, s32 x, s32 y);

/**
 * Loads a texture image into VRAM at the given rectangle and returns the texture page ID for that
 * image format and position.
 */
u16 LoadTPage(u32 *pix, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h) {
    RECT_LP rect;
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
    LoadImage(&rect, pix);
    return getTPage(tp, abr, x, y);
}
