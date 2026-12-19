/* identical to func_80094DF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80094D58 (matched), with its names changed by decompdecomp */
extern s32 *D_800B2900;
extern s32 D_80012824;
s32 func_80094E58(s32 *arg0);

s32 func_80094DA8(void) {
    volatile s32 sp10;

    sp10 = 0x100000;
    if ((*D_800B2900 & 0x1000000) != 0) {
        do {
            sp10 -= 1;
            if (sp10 == -1) {
                func_80094E58(&D_80012824);
                return -1;
            }
        } while ((*D_800B2900 & 0x1000000) != 0);
    }
    return 0;
}
