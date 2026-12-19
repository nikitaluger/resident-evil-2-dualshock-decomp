/* identical to func_8007EB4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SSVOL {
    s32 sp10;
    u8 pad0[0xC];
    s16 sp20;
    s16 sp22;
    u8 pad1[8];
    s16 sp2C;
    s16 sp2E;
    u8 pad2[8];
};
void func_8007CEBC(struct SSVOL *arg0);

void func_8007EB04(s32 arg0, s16 arg1, s16 arg2) {
    struct SSVOL Sv;
    s16 var_a3;
    s16 var_t0;

    var_a3 = arg1;
    var_t0 = arg2;
    if (!(arg0 & 0xFF)) {
        Sv.sp10 = 0xC0;
        if (arg1 >= 0x80) {
            var_a3 = 0x7F;
        }
        if (arg2 >= 0x80) {
            var_t0 = 0x7F;
        }
        Sv.sp20 = var_a3 * 0x102;
        Sv.sp22 = var_t0 * 0x102;
    }
    if ((arg0 & 0xFF) == 1) {
        Sv.sp10 = 0xC00;
        if (var_a3 >= 0x80) {
            var_a3 = 0x7F;
        }
        if (var_t0 >= 0x80) {
            var_t0 = 0x7F;
        }
        Sv.sp2C = var_a3 * 0x102;
        Sv.sp2E = var_t0 * 0x102;
    }
    func_8007CEBC(&Sv);
}
