/* identical to func_801912CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFB2C[];
extern s32 D_801936BC;
void func_800594EC(s32 *);
void func_80032000(void);
void func_801912CC(void) {
    s32 *p;
    s32 m1;
    s32 m2;
    s32 v;
    m1 = 0xFFEFFFFF;
    m2 = 0xBFFFFFFF;
    p = D_800CFB2C;
    *(s16 *)((u8 *)&D_801936BC + 0x1B6) = 0;
    v = *p & ~0x100;
    v &= m1;
    v &= m2;
    *p = v;
    func_800594EC(p);
    func_80032000();
}
