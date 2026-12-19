/* identical to func_80085FE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 D_800ACCBC;
extern s32 D_80011F14;
s32 func_800987D4(s32 *arg0, s32 arg1);
s32 func_800957EC(s32 arg0);
s32 func_8009580C(s32 arg0, s32 arg1);

s32 func_80085FA0(s32 arg0, s32 arg1) {
    volatile s32 sp10;

    arg1 <<= 0xF;
    sp10 = arg1;
    if (D_800ACCBC < arg0) {
        do {
            sp10 -= 1;
            if (sp10 == -1) {
                func_800987D4(&D_80011F14, arg1);
                func_800957EC(0);
                func_8009580C(3, 0);
                return;
            }
        } while (D_800ACCBC < arg0);
    }
}
