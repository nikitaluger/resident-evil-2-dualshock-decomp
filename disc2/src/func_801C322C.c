/* identical to func_801C3228 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
void func_800769B8(u8 *, u8 *, s32);
extern u8 D_800CC1A0[];
extern s32 D_800CE594;
extern u32 D_800CFB2C[];
extern s32 D_800CFB90;
extern u8 D_800CFBB8;
extern s32 D_800CFBE8;
extern s32 D_800CFBEC;
extern s32 D_800CFBF0;
extern u16 D_800CFC26;
extern s32 D_800D465C;
extern u8 D_800D4666;
extern s16 D_800D467E;
extern s16 D_800D4682;
extern u8 D_800D4B20[];
extern u8 D_800D5BB0;
extern u8 D_800D5BB2;
extern u8 D_800DFD0E;
extern u8 D_800E8720;
extern u8 D_800EADF4;

void func_801C322C(void) {
    u8 *p;
    s32 temp_a1;

    p = D_800CC1A0;
    D_800D4666 = D_800CFBB8;
    D_800D467E = (s16)D_800CFBE8;
    *(s16 *)((u8 *)&D_800D467E + 2) = (s16)D_800CFBEC;
    D_800D4682 = (s16)D_800CFBF0;
    *(u16 *)(D_800D4B20 + 0x18) = (u16)D_800CFC26;
    if (D_800CFB2C[0] & 0x200000) {
        D_800D465C = 0;
    } else {
        temp_a1 = D_800D465C + (func_80085E58(-1) - D_800CE594);
        D_800D465C = temp_a1;
        D_800CE594 = func_80085E58(-1);
    }
    p[0x84D4] = D_800D5BB2;
    p[0x84D5] = D_800D5BB0;
    if (D_800CFB2C[0] & 0x01000000) {
        D_800CFB90 |= 0x4000;
        *(u16 *)(p + 0x84CE) = *(u16 *)(p + 0x8642);
        func_800769B8(p + 0x8A10, p + 0x39B4, 0x3C);
    }
    if (D_800CFB2C[0] & 0x20) {
        D_800CFB90 |= 0x04000000;
    }
    if (D_800CFB2C[0] & 0x80000) {
        D_800CFB90 |= 0x20000000;
    }
    if (D_800CFB2C[0] & 0x40) {
        D_800CFB90 |= 2;
    }
    *(s32 *)(p + 0x84D0) = *(s32 *)(p + 0x39F0);
    *(u16 *)(p + 0x84D6) = *(u16 *)(p + 0x3B66);
    p[0x84CB] = p[0x3C2A];
    *(u16 *)(p + 0x84CC) = *(u16 *)(p + 0x3C28);
    p[0x84C8] = D_800E8720;
    p[0x84C9] = D_800EADF4;
    p[0x84C5] = p[0x23F9];
    p[0x84CA] = D_800DFD0E;
}
