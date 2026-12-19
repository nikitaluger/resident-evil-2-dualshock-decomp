/* adapted from similar verified C in func_8006A574 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 f0;
    u8 pad1[0xB];
    u8 fC;
} S_D_800D5BF0;

typedef struct {
    volatile s32 f0;
    u8 pad1[0x4C5C - 4];
    u8 f4C5C;
    u8 pad2[0x4C7C - 0x4C5D];
    u8 f4C7C;
    u8 pad3[0x4D04 - 0x4C7D];
    u8 f4D04;
    u8 pad4[0x4D34 - 0x4D05];
    u8 f4D34;
} S_D_800CFBD8;

typedef struct {
    s16 v;
} S_D_800AA1A0;

extern struct S_D_800D5BF0 D_800D5BA8;
extern vu8 D_800D5BA9;
extern vu8 D_800D5BCE;
extern vu8 D_800D5BCF;
extern struct S_D_800AA1A0 D_800AA160[];
extern struct S_D_800CFBD8 D_800CFB90;
extern u8 D_800D49F4[];
extern u8 D_800D49F6[];

s32 func_80077318(s32 arg0, u32 arg1);
void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002C350(s32 arg0);
void func_80031FB0(s32 arg0);
void func_80074B68(void);
void func_80072C24(void);
void func_80074F04(void);
s32 func_80069538(void);
void func_80075464(s32 arg0);
void func_80073A68(void);
void func_80073E88(void);
void func_800743B0(void);
void func_800693D0(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void func_80073308(u8 arg0);

void func_8006A574(void) {
    struct S_D_800D5BF0 *pb;
    struct S_D_800CFBD8 *base;
    struct S_D_800AA1A0 *pAA;
    u8 *temp;

    pb = &D_800D5BA8;
    pb->f0 = 1;
    D_800D5BA9 = 3;
    D_800D5BCE = 0;
    D_800D5BCF = 0;
    base = &D_800CFB90;
    if (base->f0 & 0x04000000) {
        pAA = D_800AA160;
        pAA->v = 2;
        if (func_80077318((s32)&base->f4C7C, 0xF) != 0) {
            pAA->v = 3;
        }
        temp = &base->f4D34;
        if (func_80077318((s32)temp, 0x40) != 0) {
            pAA->v = 5;
        }
        if (func_80077318((s32)temp, 0x3C) != 0) {
            pAA->v = 6;
        }
        if (func_80077318((s32)temp, 0x4F) != 0) {
            pAA->v = 8;
        }
        if (func_80077318((s32)temp, 0x5A) != 0) {
            pAA->v = 9;
        }
        if (func_80077318((s32)temp, 0x69) != 0) {
            pAA->v = 0xB;
        }
        if (func_80077318((s32)&base->f4D04, 0x2B) != 0) {
            pAA->v = 0xC;
        }
        if (func_80077318((s32)&base->f4C5C, 0x24) != 0) {
            pAA->v = 0xE;
        }
    }
    func_8002C1A0(0x200, -0x1800, 7, 1);
    __repair_rows: {
        func_80031FB0(1);
        func_80074B68();
        func_80072C24();
        func_80074F04();
        func_80075464(func_80069538());
        func_80073A68();
        func_80073E88();
        func_800743B0();
        func_800693D0(0x10, 0xAF, 2, D_800D49F4[pb->fC * 4]);
        func_80073308(D_800D49F6[pb->fC * 4]);
    }
if (func_8002C350(0) == 0) goto __repair_rows;
}
