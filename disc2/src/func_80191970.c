/* identical to func_80191958 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_80191AC0(void);
void func_80191B28(void);
void func_80031FB0(s32);
void func_8003216C(s32);
void func_800594EC(void);
void func_800599D8(s32, s32);

extern s32 D_800CFB2C;
extern s8 D_800DFD0F;
extern u8 D_800DFD11;
extern u8 D_800DFD13;
extern s8 D_80197018;

void func_80191970(void) {
    u8 *p;
    s32 g;
    s8 *q;

    func_800594EC();
    func_800599D8(0x11, 0);
    p = &D_800DFD11;
    *p = 2;
    func_80031FB0(1);
    if (D_800CFB2C & 2) {
        func_80191AC0();
        if (*p != 0) {
            do {
                func_80031FB0(1);
            } while (D_800DFD11 != 0);
        }
        func_8003216C(0);
        while (D_800CFB2C & 0x200) {
            func_80031FB0(1);
        }
        func_80191B28();
        if (D_800DFD13 == 2) {
            s32 *pg = &D_800CFB2C;
            *pg &= ~2;
        }
    } else {
        func_80191AC0();
        func_80191B28();
    }
    D_800DFD0F = 1;
    g = D_800CFB2C;
    q = &D_80197018;
    *q = 1;
    if (g & 8) {
        *q = 3;
    }
    if (g & 0x01000000) {
        *q = 5;
    }
}
