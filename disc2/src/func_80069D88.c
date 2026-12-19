/* identical to func_80069D88 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void func_800906E4(struct RECT *rect, u32 arg1, u32 arg2);
void func_80090358(s32 arg0);

void func_80069D88(register u32 base, register u32 object) {
    struct RECT rect;

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (s16)(((base % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (base / 3) * 0x1E + 0x100;
    {
        u32 dst_x = (object % 3) * 0x28;
        u32 dst_y = 0x100 + 0x1E * (object / 3);
        func_800906E4(&rect, 0x2C0 + ((dst_x - 0x80) >> 1), dst_y);
    }
    func_80090358(0);
}
