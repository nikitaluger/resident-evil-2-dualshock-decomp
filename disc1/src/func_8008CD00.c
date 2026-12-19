extern s16 D_800AC348[];
extern s16 D_800AD348[];

s32 func_8008CD00(s32 arg0) {
    if (arg0 < 0x801) {
        if (arg0 < 0x401) {
            return D_800AD348[arg0];
        }
        return D_800AD348[0x800 - arg0];
    }
    if (arg0 < 0xC01) {
        return -D_800AC348[arg0];
    }
    return -D_800AD348[0x1000 - arg0];
}
