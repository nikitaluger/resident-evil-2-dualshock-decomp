extern s32 D_800AD210;
extern s32 D_800AD1F4[];
s32 func_8008B194(s32 arg0, s32 arg1, s32 *arg2);

s32 func_8008B010(s32 arg0, s32 arg1) {
    if (D_800AD1F4[10] == 0) {
        if (D_800AD1F4[0] != 0) {
            if (D_800AD210 == 1) {
                D_800AD1F4[6] = 0x1F;
                D_800AD210 = 2;
                D_800AD1F4[8] = 0xB;
                return func_8008B194(arg0 & 0xFF, arg1, &D_800AD1F4[10]);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
