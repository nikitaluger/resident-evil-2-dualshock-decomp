/* identical to func_80084EC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800DCC20[];
extern u16 D_800EADA0;
extern s32 D_800EADA8[];
void func_80084EFC(s32 arg0);

void func_80084E78(s16 arg0) {
    if ((arg0 >= 0 && arg0 < 0x10) && (D_800DCC20[arg0] == 1)) {
        func_80084EFC(D_800EADA8[arg0]);
        D_800DCC20[arg0] = 0;
        D_800EADA0 -= 1;
    }
}
