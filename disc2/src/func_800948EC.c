/* identical to func_80094934 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80094BEC(s32 *, u32);
extern s32 D_800B27DC;
extern s32 D_800B27E0;
extern s32 D_800B2820;
extern s32 D_800B2860;

s32 *func_800948EC(s32 *arg0) {
    s32 *p = arg0;
    s32 *d = &D_800B27E0;
    s32 i = 0xF;
    s32 t;

    do {
        t = *p;
        p += 1;
        i -= 1;
        *d = t;
        d += 1;
    } while (i != -1);
    d = &D_800B2820;
    p = arg0 + 0x10;
    i = 0xF;
    do {
        t = *p;
        p += 1;
        i -= 1;
        *d = t;
        d += 1;
    } while (i != -1);
    func_80094BEC(&D_800B27DC, 0x20U);
    func_80094BEC(&D_800B2860, 0x20U);
    return arg0;
}
