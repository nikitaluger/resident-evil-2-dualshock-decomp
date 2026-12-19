s16 SsVabOpenHeadSticky();
s32 SsVabClose();
s32 SsVabTransBody();
s32 func_80098874();
extern s8 D_800D4C4C[];
extern s32 D_800D75B0;
extern s32 D_800DBB88;
extern char D_801FA9F8[];

void func_80193424(s32 arg0) {
    u32 lit_801FAA00;
    s8 temp_v0;
    s8 *p;

    lit_801FAA00 = 0x801FAA00;
    func_80098874(lit_801FAA00, 0x801A4220, arg0);
    p = D_800D4C4C;
    D_800D75B0 = *(s32 *)(arg0 + 0x801FA9F8) + lit_801FAA00;
    if (*p >= 0) {
        SsVabClose(*p);
        *p = -1;
    }
    D_800DBB88 = lit_801FAA00;
    do {
        temp_v0 = SsVabOpenHeadSticky(D_800D75B0, 4, 0x1020);
        D_800D4C4C[0] = temp_v0;
    } while (temp_v0 == -1);
    SsVabTransBody(0x801A4E88, D_800D4C4C[0]);
}
