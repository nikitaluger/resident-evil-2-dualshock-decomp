/* identical to func_80090178 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800B26BC;
extern u8 D_800B26BE[];
extern u8 D_800B26BF;
extern s32 D_8001250C;
extern void (*D_800B26B8)(s32 *, s32, u8, u8);

s32 func_80090130(s32 arg0) {
    s32 old = D_800B26BE[0];
    s32 level = arg0 & 0xFF;

    D_800B26BE[0] = arg0;
    if (level != 0) {
        D_800B26B8(&D_8001250C, level, D_800B26BC, D_800B26BF);
    }
    return old;
}
