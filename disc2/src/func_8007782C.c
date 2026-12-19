/* identical to func_80077874 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 D_800CBBD0[];
extern u8 D_800CE598;
extern u32 D_800AB1D4;
void func_800778DC(void);

void func_8007782C(void) {
    struct SVECTOR Svec;
    register u32 D0;
    register u32 D1;
    register u32 D2;

    (void)Svec;
    func_800778DC();
    D0 = *(u32 *)D_800CBBD0;
    D1 = (u32)((u8 *)D_800CBBD0 - 0x7800) + (u32)D_800CE598 * 0x3C00;
    D2 = 40;
    D0 = (D0 - D1) / D2;
    if (D_800AB1D4 < D0) {
        D_800AB1D4 = D0;
    }
}
