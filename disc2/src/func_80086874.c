/* identical to func_800868BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800ACCC4;
extern s32 D_800ACCC8;
extern void func_8008606C(s32, void *);
extern void func_80086AF0(s32 *, s32);
extern void func_80086A48(void);
extern void func_800868C4(void);

void *func_80086874(void) {
    func_80086AF0(&D_800ACCC8, 8);
    *D_800ACCC4 = 0;
    func_8008606C(3, func_800868C4);
    return func_80086A48;
}
