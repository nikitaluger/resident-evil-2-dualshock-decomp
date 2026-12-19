/* identical to func_8008CD90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800ABB04[];
extern s16 D_800ACB04[];
extern s16 D_800AD304[];

s32 func_8008CD48(s32 arg0) {
    s32 a = arg0;

    if (a < 0) {
        a = -a;
    }
    a &= 0xFFF;
    if (a < 0x801) {
        if (a < 0x401) {
            return D_800AD304[0x400 - a];
        }
        return -D_800ACB04[a];
    }
    if (a < 0xC01) {
        return -D_800AD304[0xC00 - a];
    }
    return D_800ABB04[a];
}
