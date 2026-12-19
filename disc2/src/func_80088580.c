/* identical to func_800885C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008603C(void);
void func_8008606C(s32 arg0, void *arg1);
void func_80088AD8(void);
s32 func_8008796C(s32 arg0, s32 arg1);
s32 func_80087EB8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800987D4(void *arg0);
void func_8009884C(void *arg0, void *arg1);

extern u8 D_800121F0[];
extern u8 D_800121FC[];
extern s32 D_800ACDA8;
extern s32 D_800ACDAC;
extern s32 D_800ACDB8;
extern s32 D_800ACDBC;
extern s8 D_800ACDC8;
extern s8 D_800ACDC9;
extern s8 *D_800AD070;
extern s8 *D_800AD078;
extern u8 *D_800AD07C;
extern s32 *D_800AD080;
extern volatile s8 D_800AD088;
extern volatile u8 D_800AD089;
extern volatile u8 D_800AD08A;
extern u8 D_800AD08C[];

s32 func_80088580(void) {
    func_800987D4(D_800121F0);
    func_8009884C(D_800121FC, D_800AD08C);
    D_800ACDC9 = 0;
    D_800ACDC8 = 0;
    D_800ACDAC = 0;
    D_800ACDA8 = 0;
    D_800ACDBC = 0;
    D_800ACDB8 = 0;
    func_8008603C();
    func_8008606C(2, func_80088AD8);
    *D_800AD070 = 1;
    if (*D_800AD07C & 7) {
        do {
            *D_800AD070 = 1;
            *D_800AD07C = 7;
            *D_800AD078 = 7;
        } while (*D_800AD07C & 7);
    }
    D_800AD08A = 0;
    D_800AD089 = D_800AD08A;
    (*(volatile s8 *)((char *)D_800AD08C - 0x4)) = 2;
    *D_800AD070 = 0;
    *(volatile u8 *)D_800AD07C = 0;
    *(volatile s32 *)D_800AD080 = 0x1325;
    func_80087EB8(1, 0, 0, 0);
    if (D_800ACDB8 & 0x10) {
        func_80087EB8(1, 0, 0, 0);
    }
    if (func_80087EB8(0xA, 0, 0, 0) != 0) {
        return -1;
    }
    if (func_80087EB8(0xC, 0, 0, 0) != 0) {
        return -1;
    }
    return -(func_8008796C(0, 0) != 2);
}
