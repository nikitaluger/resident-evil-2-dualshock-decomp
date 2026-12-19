/* identical to func_80086794 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800ACC9C[];
extern s32 D_800ACCBC;
extern s32 *D_800ACCC0;
extern void func_80086848(s32 *arg0, s32 arg1);
extern void func_8008606C(s32 arg0, void *arg1);
extern s32 func_8008681C(s32 arg0, s32 arg1);
extern void func_800867A4(void);

void *func_8008674C(void) {
    *D_800ACCC0 = 0x107;
    D_800ACCBC = 0;
    func_80086848(D_800ACC9C, 8);
    func_8008606C(0, func_800867A4);
    return func_8008681C;
}
