/* identical to St_init01 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80012FB8(s32, s32, s32, void *);
s32 func_8002C1A0(s32, s32, s32, s32);
s32 func_8002C350(s32);
s32 func_80031FB0(s32);
s32 func_800693D0(s32, s32, s32, s32);
s32 func_80069C40(s32, s32, s32);
s32 func_80070E10(void);
s32 func_80071094(void);
s32 func_80072C24(void);
s32 func_80073308(s32);
s32 func_80073E88(void);
s32 func_80074B68(void);
s32 func_80074F04(void);
s32 func_80091264(s32 *, s32, s32, s32, s32);
extern char D_80011D34[];
extern u8 D_800CC1A0[];
extern u8 D_800D03E0[];
extern u8 D_800D4A20[];
extern s16 D_800D4C88;
extern u8 D_800D5BA8[];
extern s8 D_800D5BA9;
extern u8 D_800D5BBC;
extern u8 D_800D5BCC;
extern s8 D_800D5BCD;
extern s16 D_800D7624;

void func_8006F8B8(void) {
    u8 temp_a1;
    u8 temp_a1_2;
    s32 var_s0;
    u8 *pG;
    u8 *pSt;
    u8 *__slot;

    func_80012FB8(0xA9, 0x8019C000, 0, D_80011D34);
    pSt = D_800D5BA8;
    pSt[0] = 1;
    D_800D5BA9 = 3;
    D_800D5BCD = 0;
    D_800D5BCC = 0;
    var_s0 = 5;
    func_80070E10();
    pG = D_800CC1A0;
    func_80091264((s32 *) (pSt + 0xFE8), 0, 0, (D_800D03E0[D_800D5BBC * 0x1F8] & 0xF) | 0x80, 0);
    func_80091264((s32 *) (pSt + 0xFF4), 0, 0, (D_800D03E0[D_800D5BBC * 0x1F8] & 0xF) | 0x80, 0);
    __slot = pG + D_800D5BCC * 4;
    temp_a1 = __slot[0x8880];
    func_80069C40(7, temp_a1, (temp_a1 * 0x4B0) + 0x8019C000);
    D_800D4C88 = 1;
    D_800D7624 = 0;
    pG = D_800CC1A0;
    do {
        var_s0 -= 1;
        __slot = pG + ((pSt[0x24] + var_s0) & 0x3F) * 4;
        temp_a1_2 = __slot[0x8880];
        func_80069C40((var_s0 * 3 + 10), temp_a1_2, (temp_a1_2 * 0x4B0) + 0x8019C000);
    } while (var_s0 != 0);
    func_8002C1A0(0x200, -0x1800, 7, 1);
    do {
        func_80031FB0(1);
        func_80071094();
        func_80074B68();
        func_80072C24();
        func_80074F04();
        func_80073E88();
        __slot = pG + pSt[0xC] * 4;
        func_800693D0(0x10, 0xAF, 2, __slot[0x8854]);
        __slot = pG + pSt[0xC] * 4;
        func_80073308(__slot[0x8856]);
    } while (func_8002C350(0) == 0);
}
