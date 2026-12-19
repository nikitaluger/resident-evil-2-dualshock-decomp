/* identical to func_8008CD00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800AC304[];
extern s16 D_800AD304[];

s32 func_8008CCB8(s32 arg0) {
    if (arg0 < 0x801) {
        if (arg0 < 0x401) {
            return D_800AD304[arg0];
        }
        return D_800AD304[0x800 - arg0];
    }
    if (arg0 < 0xC01) {
        return -D_800AC304[arg0];
    }
    return -D_800AD304[0x1000 - arg0];
}
