struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void func_8009072C(struct RECT *rect, u32 arg1, u32 arg2);
void DrawSync(s32 arg0);

void moveItemIcon(register u32 base, register u32 object) {
    struct RECT rect;

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (s16)(((base % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (base / 3) * 0x1E + 0x100;
    {
        u32 dst_x = (object % 3) * 0x28;
        u32 dst_y = 0x100 + 0x1E * (object / 3);
        func_8009072C(&rect, 0x2C0 + ((dst_x - 0x80) >> 1), dst_y);
    }
    DrawSync(0);
}
