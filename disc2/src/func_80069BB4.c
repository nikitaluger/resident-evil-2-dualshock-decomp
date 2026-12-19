/* identical to func_80069BB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
void func_8009061C(struct RECT *rect, u32 *data_addr);
void func_80090358(s32 arg0);

void func_80069BB4(u32 set_no, u32 *data_addr) {
    struct RECT rect;

    rect.w = 0x14;
    rect.h = 0x1E;
    rect.x = (s16)(((set_no % 3) * 0x28 - 0x80) >> 1) + 0x2C0;
    rect.y = (set_no / 3) * 0x1E + 0x100;
    func_8009061C(&rect, data_addr);
    func_80090358(0);
}
