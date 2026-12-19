/* identical to func_800852C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800DCC20[];
void func_800826C8(s32 arg0);

s16 func_80085280(s16 arg0) {
    if ((arg0 >= 0 && arg0 < 0x11) && (D_800DCC20[arg0] == 2)) {
        func_800826C8(0);
        D_800DCC20[arg0] = 1;
        return arg0;
    }
    return -1;
}
