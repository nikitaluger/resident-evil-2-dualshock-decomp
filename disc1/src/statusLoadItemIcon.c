struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void LoadImage(struct RECT *rect, u32 *data_addr);
void DrawSync(s32 arg0);

void statusLoadItemIcon(u32 set_no, u32 *data_addr) {
    struct RECT rect;

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (s16)(((set_no % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (set_no / 3) * 0x1E + 0x100;
    LoadImage(&rect, data_addr);
    DrawSync(0);
}
