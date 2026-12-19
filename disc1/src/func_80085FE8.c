extern s32 D_80011F14;
s32 biosB0Printf(s32 *arg0, s32 arg1);
s32 func_80095834(s32 arg0);
s32 func_80095854(s32 arg0, s32 arg1);

s32 func_80085FE8(s32 arg0, s32 arg1) {
    volatile s32 sp10;

    arg1 <<= 0xF;
    sp10 = arg1;
    if (D_800ACD00 < arg0) {
        do {
            sp10 -= 1;
            if (sp10 == -1) {
                biosB0Printf(&D_80011F14, arg1);
                func_80095834(0);
                func_80095854(3, 0);
                return;
            }
        } while (D_800ACD00 < arg0);
    }
}
