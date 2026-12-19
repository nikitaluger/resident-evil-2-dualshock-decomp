/* identical to func_80193424 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s16 func_80085320();
s32 func_80084E78();
s32 func_80085A24();
s32 func_8009882C();
extern s8 D_800D4C04[];
extern s32 D_800D7568;
extern s32 D_800DBB40;
extern char D_801FA9F8[];

void func_80193424(s32 arg0) {
    u32 lit_801FAA00;
    s8 temp_v0;
    s8 *p;

    lit_801FAA00 = 0x801FAA00;
    func_8009882C(lit_801FAA00, 0x801A4220, arg0);
    p = D_800D4C04;
    D_800D7568 = *(s32 *)(arg0 + 0x801FA9F8) + lit_801FAA00;
    if (*p >= 0) {
        func_80084E78(*p);
        *p = -1;
    }
    D_800DBB40 = lit_801FAA00;
    do {
        temp_v0 = func_80085320(D_800D7568, 4, 0x1020);
        D_800D4C04[0] = temp_v0;
    } while (temp_v0 == -1);
    func_80085A24(0x801A4E88, D_800D4C04[0]);
}
