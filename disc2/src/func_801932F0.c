/* identical to func_801932D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80012FB8(s32, s32, s32, void *);
void func_8002BDA8(s32, s32);
void func_8002C1A0(s32, s32, s32, s32);
void func_8002C2B0(s32, s32, s32, s32);
void func_8002C324(s32);
void func_800599D8(s32, s32);
void func_800769F8(s32);
void func_80194058(void);
extern s32 D_800CFB2C;
extern s16 D_800CFBA8;
extern s8 D_800DFBD2;
extern s8 D_800DFD0F;
extern u8 D_80190080[];
extern u8 D_8019008C[];
extern u8 D_80190098[];
extern u8 D_801900A4[];
extern u8 D_80197018[];

void func_801932F0(void) {
    u8 *p = D_80197018;

    D_800DFBD2 = 0;
    if (D_800CFB2C & 1) {
        func_800599D8(0x13, 0);
        func_80012FB8(0xE7, 0x8011A000, 0, D_80190080);
    } else {
        func_800599D8(0x12, 0);
        func_80012FB8(0xD1, 0x8011A000, 0, D_8019008C);
    }
    D_800CFBA8 = 0x1C0B;
    func_800769F8(0x8011A000);
    D_800DFD0F = 1;
    func_8002C1A0(0x203, 0, 7, 0);
    func_8002C2B0(3, 0x7C00, 0, 0);
    if (D_800CFB2C & 1) {
        func_80012FB8(0xE4, 0x80198000, 0, D_80190098);
    } else {
        func_80012FB8(0xE3, 0x80198000, 0, D_801900A4);
    }
    func_80194058();
    p[9] = 2;
    *(s16 *)(p + 0x18) = 0xF0;
    *(s16 *)(p + 0x3C) = 0;
    *(s16 *)(p + 0x3E) = 0;
    *(s16 *)(p + 0x40) = 0;
    p[7] = 0;
    *(s16 *)(p + 0x14) = 0;
    *(s16 *)(p + 0x12) = 0;
    p[8] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[11] = 0;
    p[12] = 0;
    *(s16 *)(p + 0x16) = 0;
    *(s32 *)(p + 0x1C) = -1;
    p[0]++;
    func_8002BDA8(0, 0);
    func_8002C324(0);
}
