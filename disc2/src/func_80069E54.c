/* identical to func_80069E54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void func_800906E4(struct RECT *rect, u32 arg1, u32 arg2);
void func_80090358(s32 arg0);

void func_80069E54(register u32 set_no) {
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
    func_800906E4(&rect, 0x2C0 + ((dst_x - 0x80) >> 1), dst_y);
    func_80090358(0);
}
