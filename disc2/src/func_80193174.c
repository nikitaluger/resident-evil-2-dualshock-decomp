/* identical to func_8019315C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CFB2C[];
extern s8 D_800DFD0F[];
extern u8 D_80197018;
extern u8 D_80197019;
void func_80191B28(void);
s32 func_80031E9C(s32, s32);
s32 func_80031FB0(s32);

void func_80193174(void) {
    s32 temp_a0;
    s32 *p1;
    s8 *p0;

    p0 = D_800DFD0F;
    p1 = D_800CFB2C;
    *p0 = 0;
    *p1 |= 0x400;
    func_80031E9C(1, 1);
    func_80031FB0(1);
    *p0 = 1;
    if (*p1 & 0x400) {
        temp_a0 = *p1 & ~0x400;
        *p1 = temp_a0;
        if (*p1 & 8) {
            D_80197018 = 3;
            return;
        }
        if (temp_a0 & 0x01000000) {
            D_80197018 = 5;
            return;
        }
        func_80191B28();
        D_80197018 = 1;
        return;
    }
    *p1 &= 0xFFFDFFFF;
    D_80197019 = 3;
}
