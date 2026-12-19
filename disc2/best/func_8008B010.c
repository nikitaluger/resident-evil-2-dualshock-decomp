/* identical to func_8008B058 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD210;
extern s32 D_800AD238[];
s32 func_8008B194(s32 arg0, s32 arg1, s32 *arg2);

s32 func_8008B010(s32 arg0, s32 arg1) {
    if (D_800AD238[10] == 0) {
        if (D_800AD238[0] != 0) {
            if (D_800AD210 == 1) {
                D_800AD238[6] = 0x1F;
                D_800AD210 = 2;
                D_800AD238[8] = 0xB;
                return func_8008B194(arg0 & 0xFF, arg1, &D_800AD238[10]);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
