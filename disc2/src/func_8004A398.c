/* identical to func_8004A3C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80031E9C(s32, s32);
void func_80031FB0(s32);
extern s32 D_800CE2E0;
extern s16 D_800D47D4;

void func_8004A398(void) {
    s32 v;
    s32 sep_v;
    s32 k;

    v = func_80031E9C(2, D_800D47D4 + 8);
    k = 0x8011A000;
    v = (v + 3) & ~3;
    sep_v = k + v; v = sep_v;
    D_800CE2E0 = v;
    func_80031FB0(1);
}
