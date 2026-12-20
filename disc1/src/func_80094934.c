void mdecLoadQuantTable(s32 *, u32);
extern s32 mdecLumaQuantTable;
extern s32 D_800B2824;
extern s32 D_800B2864;
extern s32 mdecChromaQuantTable;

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
    mdecLoadQuantTable(&mdecLumaQuantTable, 0x20U);
    mdecLoadQuantTable(&mdecChromaQuantTable, 0x20U);
    return arg0;
}
