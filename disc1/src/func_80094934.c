void func_80094C34(s32 *, u32);
extern s32 D_800B2820;
extern s32 D_800B2824;
extern s32 D_800B2864;
extern s32 D_800B28A4;

s32 *func_80094934(s32 *arg0) {
    s32 *p = arg0;
    s32 *d = &D_800B2824;
    s32 i = 0xF;
    s32 t;

    do {
        t = *p;
        p += 1;
        i -= 1;
        *d = t;
        d += 1;
    } while (i != -1);
    d = &D_800B2864;
    p = arg0 + 0x10;
    i = 0xF;
    do {
        t = *p;
        p += 1;
        i -= 1;
        *d = t;
        d += 1;
    } while (i != -1);
    func_80094C34(&D_800B2820, 0x20U);
    func_80094C34(&D_800B28A4, 0x20U);
    return arg0;
}
