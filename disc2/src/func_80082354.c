/* identical to func_8008239C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D780C;
void func_800826C8(s32 arg0);
void func_80082674(s32 arg0, s32 *arg1);
void func_80083648(s32 arg0);
void func_80081ED8(void);

typedef struct S_Tmp8239C {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 pad3E[2];
} S_Tmp8239C;

void func_8007F430(S_Tmp8239C *arg0, s32 arg1);

typedef struct S_G8239C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 pad0E[2];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 pad18[5];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad28[2];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 pad34[2];
} S_G8239C;

extern s32 D_800C3BF0;
extern s16 D_800C43C4;
extern s16 D_800C43C6;
extern s16 D_800C43CA;
extern s16 D_800C43CC;
extern S_G8239C D_800CBC88[24];
extern s32 D_800D4C08;
extern s32 D_800D4C0C;
extern s16 D_800D4C10;
extern s16 D_800D4C12;
extern u8 D_800D4C38[0x18];
extern s16 D_800D5268;
extern s16 D_800D6BF8;
extern s16 D_800D761C;
extern s16 D_800DCC02;
extern u8 D_800DCC20[0x10];
extern s16 D_800DCC68[0xC0];
extern s8 D_800DFA96;
extern s16 D_800EADA0;
extern s16 D_800EAE58;

void func_80082354(u8 arg0) {
    S_Tmp8239C tmp;
    u16 i;
    u32 n;

    func_800826C8(0);
    D_800D5268 = 0;
    func_80082674(0x20, &D_800C3BF0);
    for (i = 0; i < 0xC0; i++) {
        D_800DCC68[i] = 0;
    }
    for (i = 0; i < 0x18; i++) {
        D_800D4C38[i] = 0;
    }
    D_800EADA0 = 0;
    for (i = 0; i < 0x10; i++) {
        D_800DCC20[i] = 0;
    }
    n = arg0 & 0xFF;
    if (n >= 0x18) {
        D_800D780C = 0x18;
    } else {
        D_800D780C = n;
    }
    tmp.unk_04 = 0x60093;
    tmp.unk_14 = 0x1000;
    tmp.unk_1C = 0x1000;
    tmp.unk_3A = 0x80FF;
    tmp.unk_08 = 0;
    tmp.unk_0A = 0;
    tmp.unk_3C = 0x4000;
    i = 0;
    if (D_800D780C != 0) {
        do {
            D_800CBC88[i].unk_02 = 0x18;
            D_800CBC88[i].unk_10 = -1;
            D_800CBC88[i].unk_00 = 0xFF;
            D_800CBC88[i].unk_1D = 0;
            D_800CBC88[i].unk_04 = 0;
            D_800CBC88[i].unk_06 = 0;
            D_800CBC88[i].unk_12 = 0;
            D_800CBC88[i].unk_14 = 0;
            D_800CBC88[i].unk_16 = 0xFF;
            D_800CBC88[i].unk_08 = 0;
            D_800CBC88[i].unk_0C = 0;
            D_800CBC88[i].unk_0A = 0x40;
            D_800CBC88[i].unk_1E = 0;
            D_800CBC88[i].unk_20 = 0;
            D_800CBC88[i].unk_22 = 0;
            D_800CBC88[i].unk_24 = 0;
            D_800CBC88[i].unk_2A = 0;
            D_800CBC88[i].unk_2C = 0;
            D_800CBC88[i].unk_2E = 0;
            D_800CBC88[i].unk_30 = 0;
            D_800CBC88[i].unk_32 = 0;
            D_800CBC88[i].unk_26 = 0;
            tmp.unk_00 = 1 << i;
            func_8007F430(&tmp, i);
            D_800DCC02 = i;
            func_80083648(1);
            i++;
        } while (i < D_800D780C);
    }
    D_800D4C10 = 0x3FFF;
    D_800D4C12 = 0x3FFF;
    D_800C43C4 = 0;
    D_800C43C6 = 0;
    D_800EAE58 = 0;
    D_800C43CA = 0;
    D_800C43CC = 0;
    D_800D4C08 = 0;
    D_800D4C0C = 0;
    D_800DFA96 = 0;
    D_800D6BF8 = 0;
    D_800D761C = 0x80;
    func_80081ED8();
}
