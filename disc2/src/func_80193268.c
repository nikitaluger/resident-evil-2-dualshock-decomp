/* identical to func_80193250 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CFB2C[];
extern s8 D_800DFD0F;
extern s8 D_80197018;
void func_80031E9C(s32, s32);
void func_80031FB0(s32);
void func_80191B28(void);

void func_80193268(void) {
    D_800CFB2C[0] |= 0x08000000;
    func_80031E9C(1, 4);
    func_80031FB0(1);
    D_800DFD0F = 1;
    D_800CFB2C[0] &= 0xF7FFFFFF;
    func_80191B28();
    D_80197018 = 1;
}
