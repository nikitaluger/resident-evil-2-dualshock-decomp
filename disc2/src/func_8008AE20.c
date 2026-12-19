/* identical to func_8008AE68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void func_80088580(void);
extern void func_8008843C(void);
extern void func_8008AEBC(void);
extern void func_8008C6E8(u32);
extern void func_80086100(s32, void (*)(void));
extern void func_8008B5A4(void);
extern void func_8008BB28(void);
extern void func_8008B2B4(void);
extern s32 D_800ACDCC;
extern s32 D_800AD1F4;
extern volatile s32 D_800C3EC0;
extern volatile s32 D_800C3EC4;
extern volatile s32 D_800C3EC8;
extern void (*D_800ACDA8)(void);
extern void (*D_800ACDAC)(void);

void func_8008AE20(void) {
    func_80088580();
    func_8008843C();
    D_800C3EC8 = 0;
    D_800C3EC4 = D_800C3EC8;
    D_800C3EC0 = 0;
    func_8008AEBC();
    func_8008C6E8(0);
    D_800ACDA8 = func_8008B5A4;
    D_800ACDAC = func_8008BB28;
    func_80086100(0, func_8008B2B4);
    D_800ACDCC = 1;
    D_800AD1F4 = 1;
}
