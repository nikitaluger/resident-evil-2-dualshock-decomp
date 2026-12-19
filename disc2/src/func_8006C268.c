/* identical to func_8006C2B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D5BA8[];
extern u8 D_800D5BAC;
extern u8 D_800D5BB4;
extern u8 D_800D5BBE;
typedef struct { u8 val; u8 pad[3]; } SD4A3C;
extern SD4A3C D_800D49F4[];
extern s32 D_80011BE8[];
extern u8 D_80098DB2;
extern u16 D_80098DB0;
extern s16 D_800D52D4;
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern u8 D_800D52D6;
extern s16 D_800CFBA8;
extern u8 D_800A7A74[];
extern u8 D_800E86F4;
extern u8 D_800A9DD9[];
extern u8 D_800D48A4[];
extern s32 D_80011BE0[];

void func_80075BE0(s32 arg0);
void func_80074118(s32 arg0);
s32 func_80012FB8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800769F8(s32 arg0);
void func_80073FCC(s32 arg0);
void func_800759B8(s32 arg0);
s32 func_8002FE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005BA00(s32 arg0, s32 arg1);
void func_800772C4(s32 arg0, u32 arg1);

void func_8006C268(void) {
    u8 *p5;
    s32 temp_s1;
    s32 temp_a2;
    s32 temp_a2_2;

    p5 = D_800D5BA8;
    temp_s1 = D_800D49F4[D_800D5BB4].val;
    temp_a2 = temp_s1 + 0x10;
    D_800D5BBE = 0;
    switch (D_800D5BAC) {
    case 0:
        D_800D52D4 = 0xAA;
        D_800D52C0 = 0x3000;
        D_800D52CC = (D_80098DB2 << 16) + D_80098DB0;
        D_800D52CC += D_800D49F4[p5[0xC]].val * 6;
        D_800D52D6 = D_800A7A74[D_800D49F4[p5[0xC]].val];
        func_80012FB8(0xAA, 0x801A0000, 2, (s32)D_80011BE0);
        D_800CFBA8 = 0x817;
        func_800769F8(0x801A0000);
        func_80073FCC(0);
        func_800759B8(0);
        *(u16 *)((s8 *)p5 + 0x4E) = 0x102;
        p5[5] = 0;
        p5[4]++;
        /* fallthrough */
    case 1:
        *(u16 *)((s8 *)p5 + 0x38) -= 12;
        /* fallthrough */
    case 2:
        if (++p5[5] >= 5) {
            p5[5] = 0;
            p5[4]++;
        }
        *(u16 *)((s8 *)p5 + 0x38) += 6;
        *(u16 *)((s8 *)p5 + 0x3A) += 8;
        *(u16 *)((s8 *)p5 + 0x48) += 8;
        *(u16 *)((s8 *)p5 + 0x40) -= 6;
        break;
    case 3:
        if (++p5[5] >= 7) {
            p5[5] = 0;
            p5[4]++;
        }
        *(u16 *)((s8 *)p5 + 0x4E) -= 0xF;
        break;
    case 4:
        *(u16 *)((s8 *)p5 + 0x4E) -= 0xF;
        *(u16 *)((s8 *)p5 + 0x38) -= 12;
        /* fallthrough */
    case 5:
        if (++p5[5] >= 5) {
            p5[5] = 0;
            p5[4]++;
        }
        *(u16 *)((s8 *)p5 + 0x38) += 6;
        *(u16 *)((s8 *)p5 + 0x3A) -= 8;
        break;
    case 6:
        if (++p5[5] >= 9) {
            func_8002FE54(0xAF0010, 0xE400, temp_a2, 0);
            p5[4]++;
        }
        break;
    case 7:
        if ((D_800E86F4 & 0x80) == 0) {
            func_8005BA00(0x04050000, 0);
            func_800772C4((s32)D_800D48A4, D_800A9DD9[temp_s1 * 8]);
            p5[4] = 8;
            p5[5] = 0;
        }
        break;
    case 8:
        *(u16 *)((s8 *)p5 + 0x38) -= 12;
        /* fallthrough */
    case 9:
        if (++p5[5] >= 5) {
            p5[5] = 0;
            p5[4]++;
        }
        *(u16 *)((s8 *)p5 + 0x38) += 6;
        *(u16 *)((s8 *)p5 + 0x3A) += 8;
        break;
    case 10:
        if (++p5[5] >= 7) {
            p5[5] = 0;
            p5[4]++;
        }
        *(u16 *)((s8 *)p5 + 0x4E) += 0xF;
        break;
    case 11:
        *(u16 *)((s8 *)p5 + 0x4E) += 0xF;
        *(u16 *)((s8 *)p5 + 0x38) -= 12;
        /* fallthrough */
    case 12:
        if (++p5[5] >= 5) {
            p5[5] = 0;
            p5[4]++;
        }
        *(u16 *)((s8 *)p5 + 0x38) += 6;
        *(u16 *)((s8 *)p5 + 0x3A) -= 8;
        *(u16 *)((s8 *)p5 + 0x40) += 6;
        break;
    case 13:
        p5[4] = 0;
        p5[3] = 0;
        p5[2] = 0;
        p5[5] = 0;
        break;
    }
    func_80075BE0(0);
    func_80074118(0);
}
