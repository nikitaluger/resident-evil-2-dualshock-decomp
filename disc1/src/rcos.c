extern s16 D_800ABB48[];
extern s16 D_800ACB48[];
extern s16 D_800AD348[];

s32 rcos(s32 arg0) {
    s32 a = arg0;

    if (a < 0) {
        a = -a;
    }
    a &= 0xFFF;
    if (a < 0x801) {
        if (a < 0x401) {
            return D_800AD348[0x400 - a];
        }
        return -D_800ACB48[a];
    }
    if (a < 0xC01) {
        return -D_800AD348[0xC00 - a];
    }
    return D_800ABB48[a];
}
