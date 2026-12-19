/* identical to func_801C2DE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_800313C0();
s32 func_80031FB0();
s16 func_801BFD9C();
s32 func_801C3A9C();
extern char D_801C3E20[];
extern u16 D_801C4272;
extern u16 D_801C42FA;

s32 func_801C2DEC(void) {
    s32 temp_s0;
    s32 temp_s1;

    func_800313C0(func_801BFD9C(0x4B, 1), 0xB2, D_801C4272 + D_801C3E20, 0x4002);
    func_800313C0(func_801BFD9C(0x4B, 1), 0xC0, D_801C42FA + D_801C3E20, 0x4002);
    func_80031FB0(2);
    temp_s0 = func_801C3A9C(0) & 1;
    temp_s1 = func_801C3A9C(1) & 1;
    temp_s0 |= temp_s1 * 2;
    return temp_s0;
}
