/* identical to func_80191B44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_8008F984(void *arg0, s32 arg1);
void func_8008FAEC(void *arg0);
void func_80191B28(void);
s32 func_8002BDA8(s32 arg0, s32 arg1, s32 *arg2);
s32 func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8008DDBC(s32 arg0, s32 arg1);
void func_80091264(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80194058(void);
extern u8 D_800CE599;
extern s32 D_800CFB2C;
extern s32 D_800D4684;
extern s8 D_800DFBD2;
extern s8 D_800DFD0F;
extern s32 D_80196AB4;
extern u8 D_80197018;
extern s8 D_80197019;
extern s8 D_8019701A;
extern s8 D_8019701B;
extern s8 D_8019701C;
extern s8 D_8019701D;
extern s8 D_8019701E;
extern s8 D_8019701F;
extern s8 D_80197020;
extern s8 D_80197021;
extern s8 D_80197025;
extern s8 D_80197026;
extern s16 D_80197028;
extern s16 D_8019702A;
extern s16 D_8019702C;
extern s16 D_8019702E;
extern s16 D_80197030;
extern s32 D_80197034;
extern s16 D_80197054;
extern s16 D_80197056;
extern s16 D_80197058;

void func_80191B5C(void) {
    s32 *pFlags;
    u8 *pT;
    u8 *base;
    u8 *p;
    u8 *temp;
    u32 i1;
    u32 i3;
    u32 off;

    func_8008DDBC(0xA0, 0x78);
    D_800DFD0F = 1;
    D_80197030 = -0x2E;
    D_80197034 = -1;
    D_800DFBD2 = 0;
    D_8019701E = 0;
    D_8019701F = 0;
    D_80197020 = 0;
    D_80197021 = 1;
    D_80197019 = 0;
    D_8019701A = 0;
    D_8019701B = 0;
    D_8019701C = 0;
    D_8019701D = 0;
    D_80197028 = 0;
    D_80197025 = 0;
    D_80197026 = 0;
    D_8019702E = 0;
    D_80197054 = 0;
    D_80197056 = 0x20;
    D_80197058 = 0;
    pFlags = &D_800CFB2C;
    pT = &D_80197018;
    if ((*pFlags) & 2) {
        (*pFlags) &= ~2;
        func_8002BDA8(2, 0, pFlags);
        func_80191B28();
        func_8002C1A0(0x100, 0, 7, 1);
        func_8002C2B0(0, 0x7F80, 0, 0);
        D_80197030 = 0xF0;
        D_80197019 = 6;
    } else {
        func_8002BDA8(0, 0, pFlags);
        func_80191B28();
        func_8002C1A0(0x200, 0, 7, 1);
        func_8002C2B0(0, 0x7C00, 0, 0);
        D_8019702C = -0x400;
        D_8019702A = 0x7C00;
        D_80197019 = 1;
    }
    i3 = 0;
    base = (u8 *)&D_80196AB4;
    do {
        i1 = 0;
        off = i3 << 5;
        p = base;
        do {
            temp = (u8 *)off;
            temp += (s32)p;
            func_8008FAEC(temp);
            func_8008F984(temp, 1);
            i1 += 1;
            p += 0x10;
        } while (i1 < 2);
        i3 += 1;
    } while (i3 < 2);
    func_80091264(pT + 0x20, 0, 0, 0xC8, 0);
    func_80091264(pT + 0x2C, 0, 0, 0xC8, 0);
    func_80194058();
    *pT += 1;
    if (D_800CE599 & 0x20) {
        D_800D4684 |= ~0x20FF;
    } else {
        D_800D4684 &= 0x2001;
    }
}
