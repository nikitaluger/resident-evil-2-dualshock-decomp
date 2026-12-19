struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void func_8009072C(struct RECT *rect, u32 arg1, u32 arg2);
void DrawSync(s32 arg0);

void drawItemIcon(register u32 set_no) {
    u32 dst_x;
    u32 dst_y;
    u32 x = 0x102A8;
    struct RECT rect;

    rect.x = x;
    rect.y = 0x100;
    rect.w = 0x14;
    dst_x = (set_no % 3) * 0x28;
    rect.h = 0x1E;
    dst_y = 0x100 + 0x1E * (set_no / 3);
    func_8009072C(&rect, 0x2C0 + ((dst_x - 0x80) >> 1), dst_y);
    DrawSync(0);
}
