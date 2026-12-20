
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT_LP;

s32 func_8009061C(RECT_LP *rect, u32 *pix);
u16 func_8008F7A4(s32 tp, s32 abr, s32 x, s32 y);

u16 func_8008F4F4(u32 *pix, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h) {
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
    func_8009061C(&rect, pix);
    return func_8008F7A4(tp, abr, x, y);
}
