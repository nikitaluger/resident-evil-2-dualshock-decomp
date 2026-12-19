/* identical to func_80053528 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80052B10(void);
void func_80052C78(void);
void func_80052DF8(void);
void func_80052F14(void);
void func_80053110(s32 arg0, s32 arg1);
void func_8005321C(void);
void func_800532B0(void);
void func_8005336C(void);
s32 func_8005349C(s32 arg0, s32 arg1);
void func_8005369C(void);
void func_800772C4(s32 arg0, u32 arg1);
void func_800772EC(s32 arg0, u32 arg1);
s32 func_80077318(s32 arg0, u32 arg1);
void func_80010778(s32 arg0, s32 *arg1, s32 arg2);
extern u8 D_800A7484[];
extern void *D_800CE2DC;
extern s32 D_800CFB2C[];
extern s16 D_800D47D4;
extern s16 D_800D47D6;
extern s32 D_800D8C74;
extern s8 D_800D8C80;

void func_80053500(void) {
    if (D_800CFB2C[0] & 0x01000000) {
        if (func_80077318((s32)&D_800CFB2C[0x1366], func_8005349C(D_800D47D4, D_800D47D6)) == 0) {
            func_800772C4((s32)&D_800CFB2C[0x1338], 0xFF);
        } else {
            func_800772EC((s32)&D_800CFB2C[0x1338], 0xFF);
        }
    }
    func_80010778(0x1F800000, (s32 *)D_800A7484, 0x400);
    func_80052C78();
    func_80052DF8();
    func_80052F14();
    D_800D8C80 = 0;
    D_800D8C74 = *(s32 *)((u8 *)D_800CE2DC + 0x48);
    func_80053110(0, 0);
    D_800D8C74 = *(s32 *)((u8 *)D_800CE2DC + 0x4C);
    func_80053110(1, 0);
    func_8005369C();
    func_80052B10();
    func_8005321C();
    func_800532B0();
    func_8005336C();
}
